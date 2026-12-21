package net.chint.testsensorpairing;

import java.nio.ByteBuffer;
import java.util.Arrays;
import java.util.zip.CRC32;

/** Apply a big-endian list of modified SQLite pages to a separate candidate image. */
final class DatabaseImage {
    static int pageSize(byte[] image) {
        if(image==null||image.length<100)return 0;
        int n=ByteBuffer.wrap(image).getShort(16)&65535;
        if(n==1)n=65536;
        return n>=512 && (n&(n-1))==0 && image.length%n==0 ? n : 0;
    }
    static byte[] apply(byte[] image,byte[] patch){
        int n=pageSize(image);
        if(n==0||patch.length<28)return null;
        ByteBuffer b=ByteBuffer.wrap(patch);
        if(b.getInt()!=0x57545001 || b.getInt()!=image.length)return null;
        CRC32 prior=new CRC32();
        prior.update(image);
        if(b.getInt()!=(int)prior.getValue())return null;
        int length=b.getInt(), size=b.getInt(), count=b.getInt();
        if(size!=n || length<n || length%n!=0 || count<0 || count>length/n ||
            (long)count*(4+n)!=b.remaining()-4 || length/n-image.length/n>count)return null;
        b.limit(patch.length-4);
        CRC32 crc=new CRC32();
        crc.update(patch,0,b.limit());
        if((int)crc.getValue()!=ByteBuffer.wrap(patch).getInt(b.limit()))return null;
        byte[] next=Arrays.copyOf(image,length);
        int pages=length/n, extent=image.length/n, previous=-1;
        while(b.hasRemaining()){
            int i=b.getInt();
            if(i<=previous || i>=pages || i>extent)return null;
            b.get(next,i*n,n);
            if(i==extent)extent++;
            previous=i;
        }
        return extent>=pages && pageSize(next)==n ? next : null;
    }
}
