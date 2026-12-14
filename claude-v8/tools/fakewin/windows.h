// fake windows.h: emulate macro pollution of the real header (syntax check only)
#define IN
#define OUT
#define OPTIONAL
#define CONST const
#define VOID void
#define near
#define far
#define NEAR
#define FAR
#define interface struct
#define small char
#define ERROR 0
#define DELETE (0x00010000L)
#define TRUE 1
#define FALSE 0
#define CALLBACK
#define PASCAL
#define WINAPI
#define hyper __int64
#ifndef NOMINMAX
#define min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))
#endif
typedef unsigned long DWORD;typedef int BOOL;typedef void* HANDLE;
typedef struct{DWORD dwLowDateTime,dwHighDateTime;} FILETIME;
typedef union{struct{DWORD LowPart;DWORD HighPart;};unsigned long long QuadPart;} ULARGE_INTEGER;
inline HANDLE GetCurrentProcess(){return 0;}
inline BOOL GetProcessTimes(HANDLE,FILETIME*,FILETIME*,FILETIME*,FILETIME*){return 0;}
