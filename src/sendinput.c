#include <stddef.h> /* size_t */
#include <wchar.h> /* wchar_t_t */

#define lenof(a) (int)(sizeof(a) / sizeof(*(a)))
#define s(s) (char *)s, lenof(s)-1

typedef unsigned char  uchar;
typedef unsigned short ushort;
typedef unsigned int   uint;
typedef unsigned long  ulong;
typedef long long int  i64;

#define W32 __attribute__((dllimport, stdcall))

W32 wchar_t *GetCommandLineW();
W32 wchar_t **CommandLineToArgvW(wchar_t *, int *);
W32 size_t GetStdHandle(int);
W32 int WriteFile(size_t, char *, int, int *, size_t);
W32 void ExitProcess(int) __attribute__((noreturn));
W32 uint SendInput(uint, void *, int); // LPINPUT
W32 ulong GetLastError(void);

static void Print(int fd, char *data, int len)
{
  WriteFile(GetStdHandle(-10 - fd), data, len, &(int){0}, 0);
}

/*
static void PrintInt(int fd, int x)
{
    char tmp[32];
    char *end = tmp + lenof(tmp);
    char *beg = end;
    int t = (x < 0) ? x : -x;
    do {
        *--beg = '0' - (char)(t % 10);
    } while (t /= 10);
    if (x < 0) {
        *--beg = '-';
    }
    Print(fd, beg, end-beg);
}

static size_t wcslen(wchar_t *c)
{
  size_t len = 0;
  while (*c++ != L'\0') len++;
  return len;
}
*/

void __stdcall mainCRTStartup(void)
{
  int argc = 0;
  wchar_t **argv = CommandLineToArgvW(GetCommandLineW(), &argc);

  if (argc != 2) {
    Print(2, s("Example usage: sendinput \"[STRING]\"\n"));
    ExitProcess(1);
  }

  enum {
    INPUT_KEYBOARD = 1,
    KEYEVENTF_EXTENDEDKEY = 1,
    KEYEVENTF_KEYUP = 2,
    KEYEVENTF_UNICODE = 4,
    KEYEVENTF_SCANCODE = 8,
  };

  struct { // INPUT
    ulong type;
	struct { // KEYBDINPUT, ignoring union
	  ushort wVk;
	  ushort wScan;
	  ulong dwFlags;
	  ulong time;
	  i64 dwExtraInfo; //__int3264 dwExtraInfo;
	} ki;
	char _0x[8]; // padding for MOUSEINPUT union member. can't be bothered to calc the actual hex offset
  } output[2048] = {0};

  size_t len = wcslen(argv[1]);

  for (size_t i=0, j=0; i < len && i < 1024; i++, j=i*2) {
    // key press
    output[j].type = INPUT_KEYBOARD;
    output[j].ki.wVk = 0;
    output[j].ki.wScan = argv[1][i];
    output[j].ki.dwFlags = KEYEVENTF_UNICODE | 0;
    output[j].ki.dwExtraInfo = 0;
    // key release
    output[j+1].type = INPUT_KEYBOARD;
    output[j+1].ki.wVk = 0;
    output[j+1].ki.wScan = argv[1][i];
    output[j+1].ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
    output[j+1].ki.dwExtraInfo = 0;
  }

  size_t sent = SendInput(len*2, output, sizeof *output);

  if (sent != len*2) {
    Print(2, s("Failed to send all input\n"));
    ExitProcess(GetLastError());
  } else {
    ExitProcess(0);
  }
}
