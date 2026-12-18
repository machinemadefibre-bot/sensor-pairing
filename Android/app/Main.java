package cn.kevinho.thermopair;

import android.Manifest;
import android.app.Activity;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.graphics.Insets;
import android.graphics.BitmapFactory;
import android.net.Uri;
import android.os.Bundle;
import android.util.AtomicFile;
import android.view.*;
import android.webkit.*;
import android.widget.FrameLayout;
import org.json.*;
import java.io.*;
import java.util.*;
import java.util.zip.*;
import static java.nio.charset.StandardCharsets.UTF_8;

public final class Main extends Activity {
    private static final String HOME="https://appassets.androidplatform.net/";
    private static final int CAMERA=10, ALBUM=11, SAVE=12, IMPORT=13;
    private WebView browser;
    private FrameLayout root;
    private volatile LiveCamera live;
    private AtomicFile data;
    private DatabaseFile database;
    private boolean single, loaded, resumed, granted;
    private int slots;
    private String pendingPhoto, photoTag, pendingNotice, cancelled;
    private Intent pending;
    private int pendingRequest;
    private File pendingOutput;

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        data=new AtomicFile(new File(getFilesDir(),"records.json"));
        database=new DatabaseFile(new File(getFilesDir(),"pairing.sqlite"));
        pendingOutput=new File(getCacheDir(),"outgoing");
        getWindow().setDecorFitsSystemWindows(false);
        browser=new WebView(this);
        boolean night=(getResources().getConfiguration().uiMode & android.content.res.Configuration.UI_MODE_NIGHT_MASK)==android.content.res.Configuration.UI_MODE_NIGHT_YES;
        browser.setBackgroundColor(night ? 0xff0a1530 : 0xfff5f8ff);
        root=new FrameLayout(this);
        root.addView(browser);
        root.setBackgroundColor(0xff50c8ff);
        View navigationColor=new View(this);
        navigationColor.setBackgroundColor(night?0xff0a1530:0xfff5f8ff);
        root.addView(navigationColor,new FrameLayout.LayoutParams(-1,0,Gravity.BOTTOM));
        root.setOnApplyWindowInsetsListener((v,insets)->{
            Insets i=insets.getInsets(WindowInsets.Type.systemBars() | WindowInsets.Type.ime() | WindowInsets.Type.displayCutout());
            v.setPadding(i.left,i.top,i.right,0);
            FrameLayout.LayoutParams wm=(FrameLayout.LayoutParams)browser.getLayoutParams();
            wm.bottomMargin=i.bottom;browser.setLayoutParams(wm);
            if(live!=null)live.setLayoutParams(new FrameLayout.LayoutParams(wm));
            ViewGroup.LayoutParams area=navigationColor.getLayoutParams();area.height=i.bottom;navigationColor.setLayoutParams(area);
            return WindowInsets.CONSUMED;
        });
        WebSettings s=browser.getSettings();
        s.setJavaScriptEnabled(true);
        s.setDomStorageEnabled(true);
        s.setAllowContentAccess(false);
        s.setAllowFileAccess(false);
        s.setCacheMode(WebSettings.LOAD_NO_CACHE);
        browser.addJavascriptInterface(new Host(),"Host");
        browser.setWebViewClient(new WebViewClient(){
            @Override public boolean shouldOverrideUrlLoading(WebView v,WebResourceRequest req){ return true; }
            @Override public WebResourceResponse shouldInterceptRequest(WebView v, WebResourceRequest req) {
                String u=req.getUrl().toString();
                if (!u.startsWith(HOME)) return new WebResourceResponse("text/plain","utf-8",null);
                String name=u.substring(HOME.length());
                if(name.startsWith("live/")){
                    LiveCamera session=live;
                    InputStream stream=session==null?null:session.read(name.substring(5));
                    return new WebResourceResponse("application/octet-stream",null,
                        stream==null?404:200,stream==null?"Not Found":"OK",
                        Collections.singletonMap("Cache-Control","no-store"),stream);
                }
                try {
                    if (isPhoto(name)) return new WebResourceResponse("image/jpeg",null,openFileInput(name));
                    if (name.matches("(?:assets/|static/)?[a-zA-Z0-9_.-]+\\.(js|css|html|wasm|svg|png|woff2)")) {
                        String ext=name.substring(name.lastIndexOf('.')+1);
                        String mime=ext.equals("svg")?"image/svg+xml":ext.equals("png")?"image/png":ext.equals("woff2")?"font/woff2":ext.equals("wasm")?"application/wasm":ext.equals("js")?"application/javascript":"text/"+ext;
                        return new WebResourceResponse(mime,ext.equals("wasm")||ext.equals("png")||ext.equals("woff2")?null:"utf-8",getAssets().open(name));
                    }
                } catch (IOException e) { return new WebResourceResponse("text/plain","utf-8",null); }
                return new WebResourceResponse("text/plain","utf-8",null);
            }
        });
        setContentView(root);
        if(state!=null) {
            pendingPhoto=state.getString("pendingPhoto");
            photoTag=state.getString("photoTag");
            cancelled=state.getString("cancelled");
            pending=state.getParcelable("pending");
            pendingRequest=state.getInt("pendingRequest");
        }
        browser.loadUrl(HOME+"index.html");
    }
    @Override protected void onSaveInstanceState(Bundle state) {
        super.onSaveInstanceState(state);
        state.putString("pendingPhoto",pendingPhoto);
        state.putString("photoTag",photoTag);
        state.putString("cancelled",cancelled);
        state.putParcelable("pending",pending);
        state.putInt("pendingRequest",pendingRequest);
    }
    static String photoName(){return UUID.randomUUID()+".jpg";}
    static boolean isPhoto(String name){return name!=null && name.matches("[a-f0-9-]{36}\\.jpg");}
    private void notifyUser(String msg){
        runOnUiThread(()->{
            if(loaded) browser.evaluateJavascript("notifyUser("+JSONObject.quote(msg)+")",null);
            else pendingNotice=msg;
        });
    }
    private void deliver(String file,String tag) {
        if(isDestroyed() || !"".equals(file)&&!isPhoto(file))return;
        browser.evaluateJavascript("received("+JSONObject.quote(file)+","+JSONObject.quote(tag)+")",null);
    }
    void analyze(LiveCamera session,int id,int width,int height,double focal,String matches){
        runOnUiThread(()->{
            if(session==live)browser.evaluateJavascript("liveFrame("+JSONObject.quote(session.tag)+
                ","+id+","+width+","+height+","+matches+","+focal+")",null);
        });
    }
    void endLive(LiveCamera session,String file,int id,String error){
        if(session!=live)return;
        live=null;
        session.close(!file.isEmpty());
        root.removeView(session);
        browser.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_AUTO);
        String tag=JSONObject.quote(session.tag);
        browser.evaluateJavascript("window.liveStop?.("+tag+");received("+JSONObject.quote(file)+
            ","+tag+","+id+")",null);
        if(error!=null)notifyUser(error);
    }
    private void camera(){
        if(live!=null || isFinishing() || isDestroyed())return;
        if(!resumed){deliver("",photoTag);return;}
        if(checkSelfPermission(Manifest.permission.CAMERA)!=PackageManager.PERMISSION_GRANTED) {
            requestPermissions(new String[]{Manifest.permission.CAMERA},CAMERA);
        } else {
            live=new LiveCamera(this,photoTag,single,slots);
            browser.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO_HIDE_DESCENDANTS);
            browser.clearFocus();
            getWindow().getInsetsController().hide(WindowInsets.Type.ime());
            root.addView(live,new FrameLayout.LayoutParams((FrameLayout.LayoutParams)browser.getLayoutParams()));
        }
    }
    @Override public void onRequestPermissionsResult(int req,String[] names,int[] grants) {
        if(req!=CAMERA)return;
        boolean allowed=grants.length>0 && grants[0]==PackageManager.PERMISSION_GRANTED;
        if(!allowed)notifyUser("相机权限未开启");
        if(!loaded)cancelled=photoTag;
        else if(!allowed)deliver("",photoTag);
        else if(resumed)camera();
        else granted=true;
    }
    private void export(String name,String type,String content) {
        try(OutputStream out=new FileOutputStream(pendingOutput)){
            if(name.endsWith(".xlsx")) {
                JSONObject parts=new JSONObject(content);
                try(ZipOutputStream zip=new ZipOutputStream(out)){
                    Iterator<String> names=parts.keys();
                    while(names.hasNext()) {
                        String path=names.next();
                        zip.putNextEntry(new ZipEntry(path));
                        zip.write(parts.getString(path).getBytes(UTF_8));
                        zip.closeEntry();
                    }
                }
            } else out.write(content.getBytes(UTF_8));
        } catch(IOException | JSONException e) {notifyUser("导出文件生成失败");return;}
        saveAs(name,type,null);
    }
    private void saveAs(String name,String type,String source){
        Intent i=new Intent(Intent.ACTION_CREATE_DOCUMENT).setType(type).addCategory(Intent.CATEGORY_OPENABLE)
            .putExtra(Intent.EXTRA_TITLE,name);
        runOnUiThread(()->{pendingPhoto=source;startActivityForResult(i,SAVE);});
    }
    public final class Host {
        @JavascriptInterface public void ready(){
            runOnUiThread(()->{
                loaded=true;
                if(pendingNotice!=null){notifyUser(pendingNotice);pendingNotice=null;}
                if(cancelled!=null){deliver("",cancelled);cancelled=null;}
                if(pending!=null) processResult(pendingRequest,pending);
            });
        }
        @JavascriptInterface public void savePhoto(String file){
            if(!isPhoto(file) || !getFileStreamPath(file).isFile()){notifyUser("原图不存在");return;}
            BitmapFactory.Options opts=new BitmapFactory.Options();
            opts.inJustDecodeBounds=true;
            BitmapFactory.decodeFile(getFileStreamPath(file).getPath(),opts);
            String type=opts.outMimeType==null?"application/octet-stream":opts.outMimeType;
            String ext=MimeTypeMap.getSingleton().getExtensionFromMimeType(type);
            saveAs(getApplicationInfo().loadLabel(getPackageManager())+"-原图-"+file.substring(0,8)+"."+(ext==null?"bin":ext),type,file);
        }
        @JavascriptInterface public void capture(boolean one,String tag,int enabled){
            runOnUiThread(()->{photoTag=tag;single=one;slots=enabled;camera();});
        }
        @JavascriptInterface public void liveResult(String tag,int id,String points,String action,String label,int scanned){
            LiveCamera session=live;
            if(session!=null && session.tag.equals(tag))session.result(id,points,action,label,scanned);
        }
        @JavascriptInterface public void choose(boolean text,String tag) {
            Intent i=new Intent(Intent.ACTION_OPEN_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE).setType(text?"*/*":"image/*");
            runOnUiThread(()->{if(!text)photoTag=tag;startActivityForResult(i,text?IMPORT:ALBUM);});
        }
        @JavascriptInterface public String read(){
            if(!data.getBaseFile().exists())return "";
            try {
                byte[] bytes=data.readFully();
                return bytes.length==0?null:new String(bytes,UTF_8);
            } catch(IOException e){return null;}
        }
        @JavascriptInterface public String readDatabase(){ return database.read(); }
        @JavascriptInterface public boolean writeDatabase(String encoded){ return database.save(encoded,false); }
        @JavascriptInterface public boolean writeDatabasePages(String encoded){ return database.save(encoded,true); }
        @JavascriptInterface public void discard(String file){if(isPhoto(file)) deleteFile(file);}
        @JavascriptInterface public void save(String name,String mime,String content){export(name,mime,content);}
        @JavascriptInterface public void close(){runOnUiThread(Main.this::finish);}
    }
    private static void copy(InputStream from,OutputStream to) throws IOException {
        byte[] buf=new byte[65536];
        int n;
        while((n=from.read(buf))!=-1) to.write(buf,0,n);
    }
    @Override protected void onActivityResult(int request,int result,Intent answer) {
        super.onActivityResult(request,result,answer);
        if(result!=RESULT_OK || answer==null)return;
        if(!loaded && request!=SAVE) {
            pending=answer;
            pendingRequest=request;
            return;
        }
        processResult(request,answer);
    }
    private void processResult(int request,Intent answer) {
        pending=null;
        String tag=photoTag;
        Uri uri=answer.getData();
        if(uri==null) return;
        File source=pendingPhoto==null?pendingOutput:getFileStreamPath(pendingPhoto);
        new Thread(()->{
            try {
                if(request==SAVE) {
                    try(InputStream from=new FileInputStream(source);OutputStream to=getContentResolver().openOutputStream(uri,"wt")){
                        if(to==null) throw new IOException();
                        copy(from,to);
                    }
                    notifyUser("文件已保存");
                } else if(request==ALBUM) {
                    String file=photoName();
                    try(InputStream from=getContentResolver().openInputStream(uri);OutputStream to=openFileOutput(file,MODE_PRIVATE)){
                        if(from==null) throw new IOException();
                        copy(from,to);
                    }
                    runOnUiThread(()->deliver(file,tag));
                } else if(request==IMPORT){
                    ByteArrayOutputStream content=new ByteArrayOutputStream();
                    try(InputStream from=getContentResolver().openInputStream(uri)){
                        if(from==null) throw new IOException();
                        copy(from,content);
                    }
                    String json=JSONObject.quote(content.toString("UTF-8"));
                    runOnUiThread(()->browser.evaluateJavascript("importList("+json+")",null));
                }
            } catch(IOException | SecurityException e){notifyUser(request==ALBUM?"相册读取失败":"文件读写失败");}
        }).start();
    }
    @Override public void onBackPressed() {
        if(live!=null)endLive(live,"",0,null);
        else if(loaded)browser.evaluateJavascript("back()",null);
        else finish();
    }
    @Override protected void onPause(){
        resumed=false;
        if(live!=null)endLive(live,"",0,null);
        super.onPause();
    }
    @Override protected void onResume(){
        super.onResume();
        resumed=true;
        if(granted){granted=false;camera();}
    }
    @Override protected void onDestroy(){
        loaded=false;
        browser.removeJavascriptInterface("Host");
        browser.destroy();
        super.onDestroy();
    }
}

