# Get the latest day number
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
    Write-Output $maxDay
} else {
    Write-Error "No day files found"
    exit 1
}
