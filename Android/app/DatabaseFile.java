package net.chint.testsensorpairing;

import java.io.*;
import java.nio.file.*;
import java.util.Arrays;
import java.util.Base64;

/** A stale activity cannot overwrite a more recent snapshot. */
final class DatabaseFile {
    private static final Object LOCK=new Object();
    private final Path file;
    private byte[] snapshot;
    DatabaseFile(File path){file=path.toPath();}
    private byte[] current() throws IOException {
        if(Files.notExists(file))return new byte[0];
        byte[] data=Files.readAllBytes(file);
        if(data.length==0)throw new IOException("Empty database");
        return data;
    }
    String read(){
        synchronized(LOCK){
            try {
                snapshot=current();
                return Base64.getEncoder().encodeToString(snapshot);
            }catch(IOException e){snapshot=null;return null;}
        }
    }
    boolean save(String encoded, boolean delta) {
        synchronized(LOCK){
            try{
                if(snapshot==null || !Arrays.equals(snapshot,current()))return false;
                byte[] payload=Base64.getDecoder().decode(encoded);
                byte[] image=delta?DatabaseImage.apply(snapshot,payload):payload;
                if(DatabaseImage.pageSize(image)==0)return false;
                Path temp=file.resolveSibling(file.getFileName()+".new");
                try(FileOutputStream stream=new FileOutputStream(temp.toFile())){
                    stream.write(image);
                    stream.getFD().sync();
                }
                if(!Arrays.equals(image,Files.readAllBytes(temp)))return false;
                Files.move(temp,file,StandardCopyOption.ATOMIC_MOVE,StandardCopyOption.REPLACE_EXISTING);
                snapshot=image;
                return true;
            }catch(IOException | IllegalArgumentException e){return false;}
        }
    }
}
