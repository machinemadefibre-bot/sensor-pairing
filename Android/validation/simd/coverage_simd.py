"""Count both outcomes of each source predicate in the temporary WASM build."""
import json, re

def instrument(root,out):
    edges=[]
    for unit in ('pixels.h','vision.c'):
        path=root/'engine'/unit
        code=path.read_text(encoding='utf8').splitlines()
        active=unit=='pixels.h'
        for j,line in enumerate(code):
            def edge(term):
                index=len(edges)
                edges.append(f'{unit}:{j+1} {term}')
                return f'take_edge({index},({term}))'
            if unit=='vision.c':
                if re.search(r'^[^ /#].*?\b(push_rows|sample|denoise|local_filter|extract|map|rectify)\([^;]*\)\s*\{',line):
                    active=True
                if line.startswith('}'):
                    active=False
            if not active:
                continue
            loop=re.search(r'\bfor\s*\([^;]*;([^;]+);',line)
            if loop:
                line=line[:loop.start(1)]+edge(loop[1])+line[loop.end(1):]
            condition=re.search(r'\bif\s*\(',line)
            if condition:
                begin=condition.end()
                depth=1
                for end in range(begin,len(line)):
                    depth+=(line[end]=='(')-(line[end]==')')
                    if not depth:
                        break
                assert not depth
                cond=line[begin:end]
                invert=cond.startswith('!(') and cond.endswith(')')
                if invert:
                    cond=cond[2:-1]
                parts=re.split(r'( && | \|\| )',cond)
                parts[::2]=[edge(term) for term in parts[::2]]
                test=''.join(parts)
                line=line[:begin]+('!('+test+')' if invert else test)+line[end:]
            if '?' in line:
                pattern=r'(level<0|level>255|add|kind==UNBIASED|kind==LOW_CONTRAST|y\+r<h|y>r|x\+r<w|x>r|kind==SHARPEN|\(v\+bias\)\*area < sum)(?=\s*\?)'
                line,n=re.subn(pattern,lambda m:edge(m[0]),line)
                assert n==line.count('?'),line
            code[j]=line
        path.write_text('\n'.join(code)+'\n',encoding='utf8')
    st=root/'stages.c'
    st.write_text(f'static unsigned int tally[{len(edges)}][2];\n'+
                  'static int take_edge(int n,int hit) { tally[n][!!hit]++; return !!hit; }\n'+
                  'unsigned int *branches(void) { return &tally[0][0]; }\n'+
                  st.read_text(encoding='utf8'),encoding='utf8')
    (out/'edges.json').write_text(json.dumps(edges,indent=2),encoding='utf8')
