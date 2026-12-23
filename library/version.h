#ifndef MYLIB_VERSION_H
#define MYLIB_VERSION_H
/* The version goes up only when functions are added, so that OpenLibrary("mylib.library", n)
 * guarantees those of version n. The revision goes up for every other release, and
 * restarts at 0 with a new version. 1.10 comes after 1.9. The date is day.month.year. */
#define LIB_VERSION  1
#define LIB_REVISION 0
#define LIB_DATE     "1.1.2026"

#define LIB_STR2(x) #x
#define LIB_STR(x) LIB_STR2(x)
#ifdef NEEDS_68020
#define LIB_BUILD "68020"
#else
#define LIB_BUILD "68000"
#endif
#define LIB_IDSTRING "mylib.library " LIB_STR(LIB_VERSION) "." LIB_STR(LIB_REVISION) \
                     " (" LIB_DATE ") " LIB_BUILD "\r\n"
#endif
