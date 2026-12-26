set EMXOMFLD_TYPE=WLINK
set EMXOMFLD_LINKER=wl.exe
set EMXOMFLD_PRELINK=0
set UNIXROOT=C:
set PATH=C:\usr\bin;%PATH%
set C_INCLUDE_PATH=C:/usr/include;C:/usr/include/os2tk45
set LIBRARY_PATH=C:/usr/lib
make -f makefile.os2 clean
make -f makefile.os2 > compile.log 2>&1
