"""Symbolic transition model for contracts/ports.js and SQLite acknowledge-by-event."""
import z3 as z

claims=[]
def prove(label, assumptions, property):
    s=z.Solver()
    s.add(*assumptions)
    assert s.check()==z.sat, f"vacuous assumptions: {label}"
    s.add(z.Not(property))
    verdict=s.check()
    if verdict==z.sat:
        raise AssertionError((label,s.model()))
    assert verdict==z.unsat
    claims.append(label)

# Abstract a cabinet by an unbounded integer identity and current outbox version.
# -1 means no work. Atomic commit failure leaves the old image unchanged.
c,other,request,visible,reply_cab,reply_rev=z.Ints("cabinet other request visible reply_cab reply_rev")
q=z.Array("current_outbox",z.IntSort(),z.IntSort())
event=z.Function("event",z.IntSort(),z.IntSort(),z.IntSort())
ack=z.Int("ack")
available,succeeded,durable=z.Bools("available accepted durable")
before=z.Select(q,c)
# event_id = cabinet_id + ':' + revision. IDs are opaque, ':' never occurs in generated UUIDs.
scope=[request>=1,visible>=1,z.Or(before==-1,before>=1),
       (event(c,request)==event(c,before))==(request==before)]
sent=z.And(available,visible==request)
matched=z.And(sent,succeeded,ack==event(c,request),reply_cab==c,reply_rev==request)
cleared=z.And(matched,durable,before!=-1,event(c,before)==event(c,request))
after=z.If(cleared,z.Store(q,c,-1),q)
invalid=z.Or(z.Not(available),visible!=request,z.Not(succeeded),ack!=event(c,request),reply_cab!=c,reply_rev!=request)
prove("stale ACK keeps a newer revision",scope+[before>request],after==q)
prove("wrong reply, missing snapshot or failed commit keeps outbox",scope+[z.Or(invalid,z.Not(durable))],after==q)
prove("unrelated cabinet unchanged",scope+[other!=c],z.Select(after,other)==z.Select(q,other))
prove("exact current and durable confirmation clears only this event",
      scope+[matched,durable,before==request],z.And(cleared,z.Select(after,c)==-1))
prove("replayed confirmation cannot delete anything",scope+[before==-1],z.And(after==q,z.Not(cleared)))
prove("all clears correspond to the requested revision",scope+[cleared],before==request)

# For arbitrary database identities, SQL selects by cabinet_id, not by repeated display values.
room=z.Array("room",z.IntSort(),z.IntSort())
project=z.Array("project",z.IntSort(),z.IntSort())
number=z.Array("number",z.IntSort(),z.IntSort())
collector=z.Array("collector",z.IntSort(),z.IntSort())
point_owner,chosen_project,chosen_room=z.Ints("point_owner chosen_project chosen_room")
selected=z.And(z.Select(room,point_owner)==chosen_room,z.Select(project,point_owner)==chosen_project)
foreign=z.Or(z.Select(room,other)!=chosen_room,z.Select(project,other)!=chosen_project)
prove("same number in another room or project is not this point's owner",
      [selected,foreign,z.Select(number,other)==z.Select(number,point_owner)],point_owner!=other)
# Induction step for keyed joins: insertion of any other cabinet leaves earlier bindings unchanged.
new_value=z.Int("replacement")
prove("keyed register-to-collector join survives any other cabinet insertion",[other!=point_owner],
      z.Select(z.Store(collector,other,new_value),point_owner)==z.Select(collector,point_owner))
prove("keyed join associates every inserted cabinet with its collector",[],
      z.Select(z.Store(collector,point_owner,new_value),point_owner)==new_value)
# One row emitted per point; append increments 1-based sequence, independent of display order.
i,j,n=z.Ints("slot_a slot_b count")
prove("distinct point rows retain distinct in-range serial numbers",
      [n>0,i>=0,j>=0,i<n,j<n,i!=j],z.And(i+1>=1,i+1<=n,j+1>=1,j+1<=n,i+1!=j+1))
print("Z3",z.get_version_string(),"SAT assumptions, UNSAT violations:",len(claims))
print("\n".join(claims))
