# Document Search Engine (COMP1028)

Build:  gcc -Wall -Wextra src/*.c -o search.exe
Run:    .\search.exe   (from the repo root)

Quick start: option 1 (folder: documents), option 2, then option 4 to search.

Corpora
- documents/  Vim manual, 133 files (included, development corpus)
- BBCSport benchmark (not included): download from
  https://github.com/derekgreene/bbc-datasets, unzip to data\bbcsport, then flatten:

  mkdir bbc_flat
  Get-ChildItem data\bbcsport -Directory | ForEach-Object { $cat = $_.Name; Get-ChildItem $_.FullName -Filter *.txt | ForEach-Object { Copy-Item $_.FullName ("bbc_flat\" + $cat + "_" + $_.Name) } }

  Load folder: bbc_flat  (737 documents)