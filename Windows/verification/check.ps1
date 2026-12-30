param([string]$Python='python',[string]$Samples='../交付/制码工具/样张')
$ErrorActionPreference='Stop'
Set-Location -LiteralPath (Split-Path $PSScriptRoot -Parent)
$ErrorActionPreference='Stop'
$dir='build/coverage-'+[guid]::NewGuid().ToString('N').Substring(0,6)
New-Item -ItemType Directory -Path $dir | Out-Null
Write-Output $dir
gcc -std=c17 -O0 -Ivendor -Isrc --coverage -c src/encoder.c -o "$dir/encoder.o"
gcc -std=c17 -O0 -Ivendor -Isrc --coverage -c src/job.c -o "$dir/job.o"
gcc -std=c17 -O0 -Ivendor -Isrc -static "$dir/encoder.o" "$dir/job.o" verification/check.c verification/native.c vendor/qrcodegen.c '-Wl,--wrap=malloc,--wrap=calloc,--wrap=__imp__strdup' -lgcov -o "$dir/check.exe"
$env:GCOV_PREFIX='.'
$env:GCOV_PREFIX_STRIP=($PWD.Path -split '[\\/]').Count
& "$dir/check.exe"
if ($LASTEXITCODE){throw "test failed $LASTEXITCODE"}
gcov -b -c -o $dir src/encoder.c src/job.c

Move-Item -LiteralPath encoder.c.gcov,job.c.gcov,job.h.gcov -Destination $dir
& $Python verification/coverage.py $dir
if($LASTEXITCODE){throw 'core coverage'}
$ErrorActionPreference='Stop'
$dir='build/desktop-'+[guid]::NewGuid().ToString('N').Substring(0,6)
New-Item -ItemType Directory -Path $dir | Out-Null
Write-Output $dir
$env:GCOV_PREFIX='.'
$env:GCOV_PREFIX_STRIP=($PWD.Path -split '[\\/]').Count
$names=@('cli','engine','job','draw','png','output','svg','label')
$all=@()
foreach ($name in $names) {
    gcc -std=gnu17 -O0 --coverage -DUNICODE -D_UNICODE -fno-ident -Ivendor -Ivendor/wasm3 -Isrc -c "src/$name.c" -o "$dir/$name.o"
    if ($LASTEXITCODE) {throw $name}
    $all+="$dir/$name.o"
}
gcc -std=gnu17 -DUNICODE -D_UNICODE -Ivendor -Isrc -c src/factory.c -o "$dir/printing.o"
if($LASTEXITCODE){throw 'factory'}
$all+="$dir/printing.o"
gcc --coverage -static verification/command.c @all build/runtime.a build/res.o -lz -lgdi32 -lwinspool -lshell32 -o "$dir/labels.exe"
if ($LASTEXITCODE){throw 'link'}
$bin="$dir/labels.exe"
$list='../交付/制码工具/样张/12B-贴纸.tsv'
'AA00BC01' | Set-Content -Encoding utf8 "$dir/one.txt"
"12345678`n`n-\n".Replace('\n',"`n") | Set-Content -Encoding utf8 "$dir/holes.txt"
1..36 | Set-Content -Encoding utf8 "$dir/many.txt"
$cases=@(
    @(0,'marks',"$dir/stickers.pdf"),
    @(0,'marks','--model','KYN28','BL',"$dir/BL.svg"),
    @(0,'marks','--model','A&B','--payload','x:1','TR',"$dir/TR.svg"),
    @(0,'plate','--model','KYN28','--payload','A:B','12B',$list,"$dir/custom-cabinet.png"),
    @(0,'plate','--model','KYN28','12B',$list,"$dir/cabinet.pdf"),
    @(2,'device','--model','KYN28','RAW',$list,"$dir/invalid.pdf"),
    @(4,'marks','--model',('X'*4000),"$dir/invalid.pdf"),
    @(0,'marks','BL',"$dir/lower.svg"),
    @(0,'plate','12B',$list,"$dir/12B.png"),
    @(0,'plate','12B',$list,"$dir/12B-贴纸.pdf",'M'),
    @(0,'plate','3',"$dir/holes.txt","$dir/holes.pdf"),
    @(3,'print','缺失文件','编号01',"$dir/report.json",'plate','12B',"$dir/missing.txt"),
    @(2,'print','缺少任务','编号02',"$dir/empty.json"),
    @(20,'print',("空队列_"+[guid]::NewGuid()),'编号03',"$dir/order.json",'plate','15-2',"$dir/one.txt",'Q'),
    @(2,'print'),
    @(0,'plate','12A',$list,"$dir/12A.pdf"),
    @(0,'plate','3',"$dir/holes.txt","$dir/3.png"),
    @(0,'plate','3B',"$dir/one.txt","$dir/3B.png"),
    @(0,'plate','15-2',"$dir/one.txt","$dir/15-2.png"),
    @(0,'plate','18-2',"$dir/one.txt","$dir/18-2.png"),
    @(0,'plate','CUSTOM',$list,"$dir/custom.png"),
    @(2,'plate','18-2+GW',$list,"$dir/bad.png"),
    @(0,'plate','9',"$dir/one.txt","$dir/9.png"),
    @(0,'device','GW',"$dir/one.txt","$dir/unit.svg",'Q'),
    @(0,'device','RAW',$list,"$dir/labels.png"),
    @(0,'device','S3',"$dir/many.txt","$dir/2pages.pdf"),
    @(2,'marks','XX',"$dir/bad.svg"),
    @(2,'plate','12B+XXX',$list,"$dir/bad.png"),
    @(2,'plate','ABC',$list,"$dir/bad.png"),
    @(2,'plate','12B',$list,"$dir/bad.svg"),
    @(2,'device','GG',$list,"$dir/bad.png"),
    @(2,'marks',"$dir/noextension"),
    @(2,'marks',"$dir/bad.bmp"),
    @(3,'device','S1',"$dir/missing.txt","$dir/bad.png"),
    @(4,'device','S2',$list,"$dir/bad.svg"),
    @(4,'plate','6',$list,"$dir/bad.png"),
    @(5,'marks',"$dir/missing/bad.pdf")
)
foreach($case in $cases){
    $params=$case[1..($case.Count-1)]
    & $bin @params | Out-Null
    if($LASTEXITCODE -ne $case[0]){throw "exit $LASTEXITCODE $params"}
}
Get-ChildItem "$dir/*.gcda" | Select-Object Name,Length
$bin="$dir/labels.exe"
[IO.File]::WriteAllBytes((Join-Path $PWD "$dir/bytes.txt"),[byte[]](0,65))
[IO.File]::WriteAllBytes((Join-Path $PWD "$dir/utf.txt"),[byte[]](255))
foreach($f in 'bytes','utf'){& $bin device RAW "$dir/$f.txt" "$dir/fail.pdf" | Out-Null; if($LASTEXITCODE -ne 3){throw "bad bytes"}}
foreach($s in ('X'*3917),('X'*4096),('X'*2400),'-'){
    $s | Set-Content -Path "$dir/invalid.txt"
    & $bin device S1 "$dir/invalid.txt" "$dir/fail.pdf" | Out-Null
    if($LASTEXITCODE -ne 4){throw "bad input"}
}
& $bin device RAW "$dir/many.txt" "$dir/too-many.png" | Out-Null
& $bin marks TR "$dir/bad.png" | Out-Null
& $bin bad 1 | Out-Null
& $bin bad 1 2 | Out-Null
& $bin bad 1 2 3 | Out-Null
& $Python verification/coverage.py $dir
Copy-Item "$dir/directions.json" "$dir/cli.json"
gcc -std=gnu17 -O0 -DUNICODE -D_UNICODE -Ivendor -Ivendor/wasm3 -Isrc -static verification/bridge.c @all build/runtime.a build/res.o '-Wl,--wrap=malloc,--wrap=calloc,--wrap=compress2,--wrap=m3_NewEnvironment,--wrap=m3_NewRuntime,--wrap=m3_LoadModule' -lgcov -lz -lgdi32 -lwinspool -lshell32 -o "$dir/bridge.exe"
if($LASTEXITCODE){throw "bridge"}
& "$dir/bridge.exe"
if($LASTEXITCODE){throw 'bridge'}
& $Python verification/coverage.py $dir
if($LASTEXITCODE){throw 'coverage'}
$envline='call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul && cbmc verification/prove.c -I src -I vendor --function ext_proof_call_validate_layout_x_x_void_x --unwind 2 --arrays-uf-always --slice-formula'
cmd.exe /d /c "$envline --unwinding-assertions --bounds-check --pointer-check --pointer-overflow-check --signed-overflow-check --unsigned-overflow-check --undefined-shift-check" | Tee-Object -FilePath build/model.log
if($LASTEXITCODE){throw 'model'}
cmd.exe /d /c "$envline --cover location" | Tee-Object -FilePath build/locations.log
& $Python verification/readback.py $Samples "$dir/12B-贴纸.pdf"
if($LASTEXITCODE){throw 'readback'}

