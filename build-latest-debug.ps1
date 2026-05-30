# Find and build the latest day
$dayFiles = Get-ChildItem -Path $PSScriptRoot -Filter "day*.cpp"
$maxDay = 0

foreach ($file in $dayFiles) {
    if ($file.BaseName -match 'day(\d+)') {
        $dayNum = [int]$matches[1]
        if ($dayNum -gt $maxDay) {
            $maxDay = $dayNum
        }
    }
}

if ($maxDay -gt 0) {
    Write-Host "Building day $maxDay..." -ForegroundColor Cyan
    & "$PSScriptRoot\build-debug.ps1" $maxDay
} else {
    Write-Host "No day files found" -ForegroundColor Red
    exit 1
}
