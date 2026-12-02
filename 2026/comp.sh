gcc -o x.exe day_$1$2.c $([ "$3" = real ] && echo -DREAL) && ./x.exe
