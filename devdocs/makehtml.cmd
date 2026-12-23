@setlocal
@set PANDOC="c:\Program Files\Pandoc\pandoc.exe"
%PANDOC% -s --shift-heading-level-by=1 --template template.txt -V docname="DREAMM 4.0 .dreamm Documentation" -V "docdesc=Documentation page for .dreamm files." -V docurl="https://dreamm.aarongiles.com/docs/v40/dreamm.html" -o dreammfile.html dreammfile.md
%PANDOC% -s --shift-heading-level-by=1 --template template.txt -V docname="DREAMMScript Documentation" -V "docdesc=Documentation about DREAMM's scripting engine." -V docurl="https://dreamm.aarongiles.com/docs/v40/dreammscript.html" -o dreammscript.html dreammscript.md
%PANDOC% -s --shift-heading-level-by=1 --template template.txt -V docname="DREAMM Developer Documentation" -V "docdesc=Documentation page for developers to extend DREAMM." -V docurl="https://dreamm.aarongiles.com/docs/v40/developer.html" -o developer.html developer.md
%PANDOC% -s --shift-heading-level-by=1 --template template.txt -V docname="DREAMM Screen Scraping" -V "docdesc=Documentation regarding DREAMM’s screen scraping engine." -V docurl="https://dreamm.aarongiles.com/docs/v40/scraping.html" -o scraping.html scraping.md
