
$Src = "C:\AES_ESS_Final"
$Dst = "C:\AES_ESS_Batches\Batch_01_EFUL_ESPL"

$Files = @(
    "eful.c",
    "eful.h",
    "eful_dbg.h",
    "eful_in_out.h",
    "eful_preproc.c",
    "eful_preproc.h",
    "eful_trans_eval.c",
    "eful_trans_eval.h",
    "eful_types.h",
    "espl.c",
    "espl.h",
    "espl_dbg.h",
    "espl_in_out.h",
    "wctl_eful.c",
    "wctl_eful.h",
    "wctl_espl.c",
    "wctl_espl.h",
    "casp_gen.h",
    "casp_pln.h",
    "casp_rat.h"
)

New-Item -ItemType Directory -Path $Dst -Force | Out-Null

foreach ($File in $Files) {
    $Path = Join-Path $Src $File

    if (Test-Path -LiteralPath $Path -PathType Leaf) {
        Copy-Item -LiteralPath $Path -Destination $Dst -Force
    }
    else {
        Write-Host "Missing: $File" -ForegroundColor Red
    }
}

Write-Host "Batch 01 ready" -ForegroundColor Green
Write-Host "Files: $((Get-ChildItem $Dst -File).Count)"

explorer.exe $Dst
