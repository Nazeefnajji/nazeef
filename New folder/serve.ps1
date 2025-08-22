$port = 5500
$prefix = "http://localhost:$port/"

Add-Type -AssemblyName System.Net.HttpListener
$listener = New-Object System.Net.HttpListener
$listener.Prefixes.Add($prefix)

function Get-ContentType($path) {
    switch ([IO.Path]::GetExtension($path).ToLower()) {
        ".html" { return "text/html; charset=utf-8" }
        ".htm"  { return "text/html; charset=utf-8" }
        ".css"  { return "text/css" }
        ".js"   { return "application/javascript" }
        ".json" { return "application/json" }
        ".png"  { return "image/png" }
        ".jpg"  { return "image/jpeg" }
        ".jpeg" { return "image/jpeg" }
        ".gif"  { return "image/gif" }
        ".svg"  { return "image/svg+xml" }
        default  { return "application/octet-stream" }
    }
}

try {
    $listener.Start()
    Write-Host "Serving $(Get-Location) at $prefix (Ctrl+C to stop)"

    while ($listener.IsListening) {
        $context = $listener.GetContext()
        $request = $context.Request
        $response = $context.Response

        $localPath = $request.Url.LocalPath.TrimStart('/')
        if ([string]::IsNullOrWhiteSpace($localPath)) { $localPath = 'index.html' }

        $fullPath = Join-Path (Get-Location) $localPath

        if (Test-Path $fullPath -PathType Leaf) {
            try {
                $bytes = [System.IO.File]::ReadAllBytes($fullPath)
                $response.StatusCode = 200
                $response.ContentType = Get-ContentType $fullPath
                $response.OutputStream.Write($bytes, 0, $bytes.Length)
            } catch {
                $msg = [Text.Encoding]::UTF8.GetBytes("Internal Server Error")
                $response.StatusCode = 500
                $response.ContentType = 'text/plain; charset=utf-8'
                $response.OutputStream.Write($msg, 0, $msg.Length)
            }
        } else {
            $msg = [Text.Encoding]::UTF8.GetBytes("Not Found")
            $response.StatusCode = 404
            $response.ContentType = 'text/plain; charset=utf-8'
            $response.OutputStream.Write($msg, 0, $msg.Length)
        }

        $response.OutputStream.Close()
    }
} finally {
    if ($listener -and $listener.IsListening) { $listener.Stop() }
    $listener.Close()
}


