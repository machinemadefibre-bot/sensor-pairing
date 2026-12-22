from pathlib import Path
from xml.etree import ElementTree
import os,re,sys,subprocess,zipfile,tempfile
from wasm import CORES, compile_core

os.chdir(Path(__file__).resolve().parent)
if "--assets" not in sys.argv:
    compile_core()
java=Path(os.environ["JAVA_HOME"])/"bin"
sdk=Path(os.getenv("ANDROID_HOME",".tools/sdk"))
bt=Path(os.getenv("BUILD_TOOLS",sdk/"build-tools"/"35.0.0" if sdk.is_absolute() else ".tools/bt/android-15"))
jar=sdk/"platforms/android-36/android.jar" if sdk.is_absolute() else sdk/"android-36/android.jar"
min_api=ElementTree.parse("AndroidManifest.xml").find("uses-sdk").attrib["{http://schemas.android.com/apk/res/android}minSdkVersion"]
out=Path(os.getenv("PAIR_APK","../交付/传感器配对.apk"))
out.parent.mkdir(exist_ok=True)
key=Path(os.getenv("PAIR_KEYSTORE",str(Path.home()/".android/thermopair-v1.p12")))
def call(*args):
    subprocess.run([str(x) for x in args],check=True)
def sign(*args):
    call(java/"java.exe","-jar",bt/"lib/apksigner.jar",*args)
if not key.exists():
    key.parent.mkdir(exist_ok=True,parents=True)
    call(java/"keytool.exe","-genkeypair","-keystore",key,"-alias","pair","-storetype","PKCS12","-storepass:env","PAIR_PASSWORD",
         "-keyalg","RSA","-keysize","3072","-dname","CN="+os.environ["USERNAME"],"-validity","10950","-noprompt")
with tempfile.TemporaryDirectory(dir=".tools") as temp:
    work=Path(temp)
    dest=work/"classes"
    dest.mkdir()
    runtime=work/"runtime"
    import shutil
    shutil.copytree("uni-x/dist/build/h5",runtime)
    for name in (*CORES,"licenses.txt"): shutil.copyfile(Path("assets")/name,runtime/name)
    # Package only offline styles. Do not request optional framework CDN decorations.
    for f in runtime.rglob("*.css"):
        f.write_bytes(re.sub(rb"url\(\s*['\"]?https?://[^)]+\)",b"none",f.read_bytes()))
    aapt=bt/"aapt2.exe"
    call(aapt,"compile","--dir","res","-o",work/"res.zip")
    call(aapt,"link","-o",work/"res.apk","-I",jar,"--manifest","AndroidManifest.xml",work/"res.zip")
    call(java/"javac.exe","-encoding","UTF-8","-source","8","-target","8","-bootclasspath",str(jar)+";"+str(bt/"core-lambda-stubs.jar"),"-d",dest,*sorted(Path("app").rglob("*.java")))
    call(java/"java.exe","-cp",bt/"lib/d8.jar","com.android.tools.r8.D8","--release","--min-api",min_api,"--lib",jar,"--output",work,*dest.rglob("*.class"))
    with zipfile.ZipFile(work/"res.apk","a") as apk:
        apk.write(work/"classes.dex","classes.dex")
        for asset in sorted(runtime.rglob("*")):
            if asset.is_file():
                apk.write(asset,"assets/"+asset.relative_to(runtime).as_posix(),
                          zipfile.ZIP_STORED if asset.suffix==".wasm" else zipfile.ZIP_DEFLATED)
    call(bt/"zipalign.exe","-f","-P","16","4",work/"res.apk",work/"aligned.apk")
    sign("sign","--ks",key,"--ks-pass","env:PAIR_PASSWORD","--v4-signing-enabled","false","--out",out,work/"aligned.apk")
    sign("verify","--verbose","--print-certs",out)
    call(bt/"zipalign.exe","-c","-P","16","4",out)
    call(aapt,"dump","badging",out)

