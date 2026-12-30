package net.chint.testsensorpairing;

import android.Manifest;
import android.app.Activity;
import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.graphics.BitmapFactory;
import android.net.Uri;
import android.os.Bundle;
import android.os.Build;
import android.os.ext.SdkExtensions;
import android.provider.MediaStore;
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
    private static final int INSTALL_PERMISSION=14, INSTALL_PHOTO=15;
    private WebView browser;
    private FrameLayout root;
    private final android.graphics.Rect safe=new android.graphics.Rect();
    private int ime,gesture;
    private volatile String windowInsets="[]";
    private boolean lightStatus,lightNavigation;
    private final Runnable idle=()->WindowUi.motion(browser,false);
    private volatile LiveCamera live;
    private LiveCamera frozen;
    private WindowUi.ScanSuccess feedback;
    private DatabaseFile database;
    private boolean single, loaded, resumed, granted;
    private int slots,backMode;
    private Object backCallback;
    private android.graphics.RectF origin=new android.graphics.RectF();
    private String pendingPhoto, photoTag, pendingNotice, cancelled;
    private String installTag,installFile,returnedPhoto;
    private boolean installGranted;
    private Intent pending;
    private int pendingRequest;
    private File pendingOutput;

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        database=new DatabaseFile(new File(getFilesDir(),"pairing.sqlite"));
        pendingOutput=new File(getCacheDir(),"outgoing");
        browser=new WebView(this);
        boolean night=(getResources().getConfiguration().uiMode & android.content.res.Configuration.UI_MODE_NIGHT_MASK)==android.content.res.Configuration.UI_MODE_NIGHT_YES;
        lightStatus=lightNavigation=!night;
        browser.setBackgroundColor(night ? 0xff0a1530 : 0xfff5faff);
        root=new FrameLayout(this);
        root.addView(browser);
        WindowUi.edge(this,root,night);
        browser.addOnLayoutChangeListener((v,l,t,r,b,ol,ot,or,ob)->sendInsets());
        browser.setOnScrollChangeListener((v,x,y,oldX,oldY)->{
            WindowUi.motion(v,true);
            v.removeCallbacks(idle);
            v.postDelayed(idle,150);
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
            installTag=state.getString("installTag");
            installFile=state.getString("installFile");
            installGranted=state.getBoolean("installGranted");
            returnedPhoto=state.getString("returnedPhoto");
            pending=state.getParcelable("pending");
            pendingRequest=state.getInt("pendingRequest");
        }
        browser.loadUrl(HOME+"index.html");
    }
    void insets(int left,int top,int right,int bottom,int keyboard,int gestures){
        safe.set(left,top,right,bottom);
        ime=keyboard;
        gesture=gestures;
        if(live!=null)live.setPadding(left,top,right,Math.max(bottom,ime));
        sendInsets();
    }
    private void sendInsets(){
        int width=browser.getWidth(),height=browser.getHeight();
        if(width==0||height==0)return;
        String next="["+safe.left+","+safe.top+","+safe.right+","+safe.bottom+","+width+","+height+","+ime+","+gesture+"]";
        if(next.equals(windowInsets))return;
        windowInsets=next;
        browser.evaluateJavascript("window.windowInsets?.(..."+next+")",null);
    }
    private void syncBars(){
        boolean page=live==null&&!reviewing();
        WindowUi.bars(getWindow(),page&&lightStatus,page&&lightNavigation);
    }
    @Override protected void onSaveInstanceState(Bundle state) {
        super.onSaveInstanceState(state);
        state.putString("pendingPhoto",pendingPhoto);
        state.putString("photoTag",photoTag);
        state.putString("cancelled",cancelled);
        state.putString("installTag",installTag);
        state.putString("installFile",installFile);
        state.putBoolean("installGranted",installGranted);
        state.putString("returnedPhoto",returnedPhoto);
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
    void analyze(LiveCamera session,int id,int width,int height,double focal,String matches,String motion){
        runOnUiThread(()->{
            if(session==live)browser.evaluateJavascript("liveFrame("+JSONObject.quote(session.tag)+
                ","+id+","+width+","+height+","+matches+","+focal+","+motion+")",null);
        });
    }
    void endLive(LiveCamera session,String file,int id,String error){
        if(session!=live)return;
        live=null;
        session.close(!file.isEmpty());
        if(!file.isEmpty() && resumed){
            frozen=session;
            frozen.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO_HIDE_DESCENDANTS);
            feedback=new WindowUi.ScanSuccess(this);
            root.addView(feedback);
        }else{
            Runnable remove=()->{root.removeView(session);syncBars();};
            if(error==null && resumed)session.collapse(origin,remove);
            else remove.run();
            browser.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_AUTO);
        }
        syncBack();
        String tag=JSONObject.quote(session.tag);
        browser.evaluateJavascript("window.liveStop?.("+tag+");received("+JSONObject.quote(file)+
            ","+tag+","+id+")",null);
        if(error!=null)notifyUser(error);
    }
    boolean reviewing(){return frozen!=null;}
    private void revealPage(){
        if(!reviewing())return;
        root.removeView(feedback);
        root.removeView(frozen);
        feedback=null;
        frozen=null;
        browser.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_AUTO);
        syncBars();
        syncBack();
    }
    private void camera(){
        if(live!=null || isFinishing() || isDestroyed())return;
        revealPage();
        if(!resumed){deliver("",photoTag);return;}
        if(checkSelfPermission(Manifest.permission.CAMERA)!=PackageManager.PERMISSION_GRANTED) {
            requestPermissions(new String[]{Manifest.permission.CAMERA},CAMERA);
        } else {
            live=new LiveCamera(this,photoTag,single,slots);
            live.setPadding(safe.left,safe.top,safe.right,Math.max(safe.bottom,ime));
            syncBars();
            browser.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO_HIDE_DESCENDANTS);
            browser.clearFocus();
            if(Build.VERSION.SDK_INT>=30)getWindow().getInsetsController().hide(WindowInsets.Type.ime());
            else getSystemService(android.view.inputmethod.InputMethodManager.class).hideSoftInputFromWindow(browser.getWindowToken(),0);
            root.addView(live,new FrameLayout.LayoutParams((FrameLayout.LayoutParams)browser.getLayoutParams()));
            live.expand(origin);
            syncBack();
        }
    }
    private void takeInstallPhoto(){
        installGranted=false;
        installFile=photoName();
        if(!launchPicker(InstallPhoto.capture(this,installFile),INSTALL_PHOTO)){
            notifyUser("无法打开系统相机");
            finishInstallPhoto(false);
        }
    }
    private void finishInstallPhoto(boolean success){
        if(installTag==null)return;
        returnedPhoto="";
        if(installFile!=null){
            revokeUriPermission(InstallPhoto.uri(this,installFile),Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
            File temp=new File(getCacheDir(),installFile);
            if(success){
                BitmapFactory.Options bounds=new BitmapFactory.Options();
                bounds.inJustDecodeBounds=true;
                BitmapFactory.decodeFile(temp.getPath(),bounds);
                if(bounds.outWidth>0 && bounds.outHeight>0 && temp.renameTo(getFileStreamPath(installFile)))
                    returnedPhoto=installFile;
                else notifyUser("安装照片保存失败");
            }
            if(returnedPhoto.isEmpty())temp.delete();
            installFile=null;
        }
        deliverInstallPhoto();
    }
    private void deliverInstallPhoto(){
        if(!loaded || returnedPhoto==null)return;
        deliver(returnedPhoto,installTag);
        returnedPhoto=installTag=null;
    }
    @Override public void onRequestPermissionsResult(int req,String[] names,int[] grants) {
        if(req!=CAMERA && req!=INSTALL_PERMISSION)return;
        boolean allowed=grants.length>0 && grants[0]==PackageManager.PERMISSION_GRANTED;
        if(!allowed)notifyUser("相机权限未开启");
        if(req==INSTALL_PERMISSION){
            if(!allowed)finishInstallPhoto(false);
            else if(resumed)takeInstallPhoto();
            else installGranted=true;
        }else if(!loaded)cancelled=photoTag;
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
        @JavascriptInterface public String windowInsets(){return windowInsets;}
        @JavascriptInterface public void systemBars(boolean status,boolean navigation){
            runOnUiThread(()->{
                lightStatus=status;
                lightNavigation=navigation;
                syncBars();
            });
        }
        @JavascriptInterface public void ready(){
            runOnUiThread(()->{
                loaded=true;
                if(pendingNotice!=null){notifyUser(pendingNotice);pendingNotice=null;}
                if(cancelled!=null){deliver("",cancelled);cancelled=null;}
                deliverInstallPhoto();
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
        @JavascriptInterface public void navigation(int mode){
            runOnUiThread(()->{backMode=mode;syncBack();});
        }
        @JavascriptInterface public float motionScale(){
            return android.animation.ValueAnimator.areAnimatorsEnabled()?
                android.provider.Settings.Global.getFloat(getContentResolver(),android.provider.Settings.Global.ANIMATOR_DURATION_SCALE,1):0;
        }
        @JavascriptInterface public void photograph(String tag){
            runOnUiThread(()->{
                if(!resumed || live!=null || installTag!=null){deliver("",tag);return;}
                installTag=tag;
                if(checkSelfPermission(Manifest.permission.CAMERA)!=PackageManager.PERMISSION_GRANTED)
                    requestPermissions(new String[]{Manifest.permission.CAMERA},INSTALL_PERMISSION);
                else takeInstallPhoto();
            });
        }
        @JavascriptInterface public void capture(boolean one,String tag,int enabled,float left,float top,float right,float bottom){
            runOnUiThread(()->{
                origin=new android.graphics.RectF(left,top,right,bottom);
                photoTag=tag;single=one;slots=enabled;camera();
            });
        }
        @JavascriptInterface public void cameraOrigin(String tag,float left,float top,float right,float bottom){
            runOnUiThread(()->{
                if(tag.equals(live==null?photoTag:live.tag))
                    origin.set(left,top,right,bottom);
            });
        }
        @JavascriptInterface public void liveDots(String tag,int id,String points){
            LiveCamera session=live;
            if(session!=null && session.tag.equals(tag))session.dots(id,points);
        }
        @JavascriptInterface public void liveResult(String tag,int id,String points,String action,String label,int scanned){
            LiveCamera session=live;
            if(session!=null && session.tag.equals(tag))session.result(id,points,action,label,scanned);
        }
        @JavascriptInterface public void liveReviewed(String tag,boolean success){
            runOnUiThread(()->{
                LiveCamera session=frozen;
                if(session==null || !session.tag.equals(tag))return;
                browser.postVisualStateCallback(0,new WebView.VisualStateCallback(){
                    @Override public void onComplete(long id){
                        if(frozen!=session)return;
                        if(success)feedback.start(session,Main.this::revealPage);
                        else revealPage();
                    }
                });
            });
        }
        @JavascriptInterface public void choose(boolean text,String tag) {
            runOnUiThread(()->{
                if(!text){
                    photoTag=tag;
                    if(Build.VERSION.SDK_INT>=33 || Build.VERSION.SDK_INT>=30 && SdkExtensions.getExtensionVersion(30)>=2){
                        if(launchPicker(new Intent(MediaStore.ACTION_PICK_IMAGES).setType("image/*"),ALBUM))return;
                    }
                }
                Intent document=new Intent(Intent.ACTION_OPEN_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE)
                    .setType(text?"*/*":"image/*");
                if(!launchPicker(document,text?IMPORT:ALBUM)){
                    if(!text)cancelAlbum(tag);
                    notifyUser("无法打开文件选择器");
                }
            });
        }
        @JavascriptInterface public String readDatabase(){ return database.read(); }
        @JavascriptInterface public boolean writeDatabase(String encoded){ return database.save(encoded,false); }
        @JavascriptInterface public boolean writeDatabasePages(String encoded){ return database.save(encoded,true); }
        @JavascriptInterface public void discard(String file){if(isPhoto(file)) deleteFile(file);}
        @JavascriptInterface public void save(String name,String mime,String content){export(name,mime,content);}
        @JavascriptInterface public void close(){runOnUiThread(Main.this::finish);}
    }
    private boolean launchPicker(Intent intent,int request){
        try{
            startActivityForResult(intent,request);
            return true;
        }catch(ActivityNotFoundException | SecurityException unavailable){
            return false;
        }
    }
    private void syncBack(){
        if(Build.VERSION.SDK_INT<33)return;
        boolean intercept=live!=null || reviewing() || backMode!=0;
        if(intercept==(backCallback!=null))return;
        if(intercept){
            android.window.OnBackInvokedCallback callback=Build.VERSION.SDK_INT>=34?
                new WindowUi.Back(this):this::onBackPressed;
            getOnBackInvokedDispatcher().registerOnBackInvokedCallback(
                android.window.OnBackInvokedDispatcher.PRIORITY_DEFAULT,callback);
            backCallback=callback;
        }else{
            getOnBackInvokedDispatcher().unregisterOnBackInvokedCallback((android.window.OnBackInvokedCallback)backCallback);
            backCallback=null;
        }
    }
    boolean route(){return live==null && backMode==3;}
    void routeBack(float progress,int direction,float vertical){
        browser.evaluateJavascript("window.routeBack?.("+progress+","+direction+","+vertical/getResources().getDisplayMetrics().density+")",null);
    }
    boolean panel(){return live==null && backMode==2;}
    void panelBack(float progress){browser.evaluateJavascript("window.panelBack?.("+progress+")",null);}
    View foreground(){return live!=null?live:browser;}
    void commitPage(Runnable reset){
        browser.evaluateJavascript("back()",ignored->browser.postVisualStateCallback(0,new WebView.VisualStateCallback(){
            @Override public void onComplete(long requestId){reset.run();}
        }));
    }
    private static void copy(InputStream from,OutputStream to) throws IOException {
        byte[] buf=new byte[65536];
        int n;
        while((n=from.read(buf))!=-1) to.write(buf,0,n);
    }
    @Override protected void onActivityResult(int request,int result,Intent answer) {
        super.onActivityResult(request,result,answer);
        // EXTRA_OUTPUT cameras normally return no data Intent.
        if(request==INSTALL_PHOTO){finishInstallPhoto(result==RESULT_OK);return;}
        if(result!=RESULT_OK || answer==null || answer.getData()==null){
            if(request==ALBUM)cancelAlbum(photoTag);
            return;
        }
        if(!loaded && request!=SAVE) {
            pending=answer;
            pendingRequest=request;
            return;
        }
        processResult(request,answer);
    }
    private void cancelAlbum(String tag){
        if(loaded)deliver("",tag);
        else cancelled=tag;
    }
    private void processResult(int request,Intent answer) {
        pending=null;
        String tag=photoTag;
        Uri uri=answer.getData();
        if(uri==null) return;
        File source=pendingPhoto==null?pendingOutput:getFileStreamPath(pendingPhoto);
        new Thread(()->{
            String file=request==ALBUM?photoName():null;
            try {
                if(request==SAVE) {
                    try(InputStream from=new FileInputStream(source);OutputStream to=getContentResolver().openOutputStream(uri,"wt")){
                        if(to==null) throw new IOException();
                        copy(from,to);
                    }
                    notifyUser("文件已保存");
                } else if(request==ALBUM) {
                    try(InputStream from=getContentResolver().openInputStream(uri);OutputStream to=openFileOutput(file,MODE_PRIVATE)){
                        if(from==null) throw new IOException();
                        copy(from,to);
                    }
                    runOnUiThread(()->deliver(file,tag));
                } else if(request==IMPORT){
                    ImportFile content;
                    try(InputStream from=getContentResolver().openInputStream(uri)){
                        if(from==null) throw new IOException();
                        content=new ImportFile(from);
                    }
                    String json=content.text==null?
                        "{sheets:"+new JSONArray(content.sheets)+",shared:"+JSONObject.quote(content.shared)+"}":
                        JSONObject.quote(content.text);
                    runOnUiThread(()->browser.evaluateJavascript("importList("+json+")",null));
                }
            } catch(IOException | SecurityException e){
                if(file!=null){
                    deleteFile(file);
                    runOnUiThread(()->cancelAlbum(tag));
                }
                notifyUser(request==ALBUM?"相册读取失败":request==IMPORT?"无法读取柜体清单或配置":"文件读写失败");
            }
        }).start();
    }
    @Override public void onBackPressed() {
        if(reviewing())return;
        if(live!=null)endLive(live,"",0,null);
        else if(loaded)browser.evaluateJavascript("back()",null);
        else finish();
    }
    @Override protected void onPause(){
        resumed=false;
        revealPage();
        if(live!=null)endLive(live,"",0,null);
        super.onPause();
    }
    @Override protected void onResume(){
        super.onResume();
        resumed=true;
        if(loaded)browser.evaluateJavascript("window.motionScale?.()",null);
        if(granted){granted=false;camera();}
        if(installGranted)takeInstallPhoto();
    }
    @Override protected void onDestroy(){
        loaded=false;
        browser.removeJavascriptInterface("Host");
        browser.removeCallbacks(idle);
        browser.destroy();
        super.onDestroy();
    }
}

