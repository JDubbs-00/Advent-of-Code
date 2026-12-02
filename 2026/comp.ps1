param([string]$Day, [string]$Part, [string]$Mode)
$flags = @()
if ($Mode -eq 'real') { $flags += '-DREAL' }
gcc -o x.exe "day_$Day$Part.c" @flags
if ($LASTEXITCODE -eq 0) { .\x.exe }
