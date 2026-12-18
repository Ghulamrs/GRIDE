// entry.cpp - Windows' entry point counts (2026-12-17); a method named main does not, nor a static one
#include <windows.h>

struct App { int main(); };
int App::main() { return 1; }

static int main(void) { return 0; }

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR line, int show)
{
    App app;
    return app.main();
}

// a main written in a namespace is tool::main, not where the program starts; extern "C" changes no name
namespace tool { int main() { return 2; } }
extern "C" { int wmain(void) { return 3; } }
