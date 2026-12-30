package net.chint.testsensorpairing;

import java.io.*;
import java.nio.ByteBuffer;
import java.nio.charset.*;
import java.util.*;
import java.util.zip.*;
import static java.nio.charset.StandardCharsets.*;

final class ImportFile {
    String text,shared;
    final List<String> sheets=new ArrayList<>();

    ImportFile(InputStream input) throws IOException {
        BufferedInputStream from=new BufferedInputStream(input);
        from.mark(4);
        int a=from.read(),b=from.read(),c=from.read(),d=from.read();
        from.reset();
        if(a=='P' && b=='K' && c==3 && d==4){
            try(ZipInputStream zip=new ZipInputStream(from)){
                ZipEntry entry;
                while((entry=zip.getNextEntry())!=null){
                    String path=entry.getName();
                    if(path.equals("xl/sharedStrings.xml"))shared=decode(zip,true);
                    else if(path.matches("xl/worksheets/[^/]+\\.xml"))sheets.add(decode(zip,true));
                }
            }
            if(sheets.isEmpty())throw new IOException();
        }else{
            text=decode(from,false);
        }
    }

    private static String decode(InputStream from,boolean xml) throws IOException {
        ByteArrayOutputStream out=new ByteArrayOutputStream();
        byte[] buffer=new byte[8192];
        for(int n;(n=from.read(buffer))!=-1;)out.write(buffer,0,n);
        ByteBuffer bytes=ByteBuffer.wrap(out.toByteArray());
        int bom=bytes.remaining()<2?0:bytes.getShort(0)&0xffff;
        Charset codec=bom==0xfeff||bom==0xfffe?UTF_16:UTF_8;
        boolean marked=bom==0xefbb && bytes.remaining()>=3 && (bytes.get(2)&255)==0xbf;
        if(!xml && codec==UTF_8 && !marked){
            java.nio.CharBuffer chars=java.nio.CharBuffer.allocate(bytes.remaining());
            if(!UTF_8.newDecoder().decode(bytes,chars,true).isError()){
                chars.flip();
                return chars.toString();
            }
            bytes.rewind();
            codec=Charset.forName("GB18030");
        }
        return codec.newDecoder().decode(bytes).toString();
    }
}
