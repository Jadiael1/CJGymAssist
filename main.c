#include <stdio.h>
#include <windows.h>
#include <stdbool.h>

bool ativo = false; // controla se o loop está ativo
bool encerrando = false;  // controla encerramento das threads

DWORD WINAPI threadShift(LPVOID lpParam) {
    while (!encerrando) {
        if (ativo) {
            keybd_event(VK_SHIFT, 0, 0, 0);               // Pressiona SHIFT
            Sleep(1);
            keybd_event(VK_SHIFT, 0, KEYEVENTF_KEYUP, 0); // Solta SHIFT
            Sleep(1); // Ajuste de tempo entre repetições
        } else {
            Sleep(2);
        }
    }
    return 0;
}

DWORD WINAPI threadShift1(LPVOID lpParam) {
    while (!encerrando) {
        if (ativo) {
            keybd_event(VK_SHIFT, 0, 0, 0);               // Pressiona SHIFT
            Sleep(1);
            keybd_event(VK_SHIFT, 0, KEYEVENTF_KEYUP, 0); // Solta SHIFT
            Sleep(1); // Ajuste de tempo entre repetições
        } else {
            Sleep(4);
        }
    }
    return 0;
}

DWORD WINAPI threadShift2(LPVOID lpParam) {
    while (!encerrando) {
        if (ativo) {
            keybd_event(VK_SHIFT, 0, 0, 0);               // Pressiona SHIFT
            Sleep(1);
            keybd_event(VK_SHIFT, 0, KEYEVENTF_KEYUP, 0); // Solta SHIFT
            Sleep(1); // Ajuste de tempo entre repetições
        } else {
            Sleep(6);
        }
    }
    return 0;
}

DWORD WINAPI threadClick(LPVOID lpParam) {
    while (!encerrando) {
        if (ativo) {
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0); // Clique do mouse (botão esquerdo)
            Sleep(30);                                      // Aguarda 30ms
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0); // Solta o mouse (botão esquerdo)
            Sleep(70); // Ajuste de tempo entre cliques
        } else {
            Sleep(50);
        }
    }
    return 0;
}

int main() {

    SHORT teclaF2;      // estado da tecla F1
    SHORT teclaShift;

    printf("Programa iniciado.\n");
    printf("Pressione F2 para ativar/desativar o envio de SHIFT.\n");
    printf("Pressione ESC para sair.\n");

    HANDLE hThreadShift = CreateThread(NULL, 0, threadShift, NULL, 0, NULL);
    HANDLE hThreadShift1 = CreateThread(NULL, 0, threadShift, NULL, 0, NULL);
    HANDLE hThreadShift2 = CreateThread(NULL, 0, threadShift, NULL, 0, NULL);
    //HANDLE hThreadClick = CreateThread(NULL, 0, threadClick, NULL, 0, NULL);

    if (!hThreadShift || !hThreadShift1 || !hThreadShift2 /*|| !hThreadClick */) {
        printf("Erro ao criar threads!\n");
        return 1;
    }

    while (1) {
        // Verifica se F2 foi pressionada
        teclaF2 = GetAsyncKeyState(VK_F2);
        if (teclaF2 & 0x0001) { // Bit 0x0001 indica "pressionado"
            ativo = !ativo;
            printf("Auto-press %s.\n", ativo ? "ATIVADO" : "DESATIVADO");
            Sleep(300); // pequena pausa para evitar duplo clique
        }

        // Sai do programa com ESC
        if (GetAsyncKeyState(VK_ESCAPE) & 0x0001) {
            // printf("Encerrando...\n");
            // break;
        }

        // Se estiver ativo, envia a tecla SHIFT
        if (ativo) {
                /*
            keybd_event(VK_SHIFT, 0, 0, 0);              // Pressiona Shift

            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);  // Clique do mouse (botão esquerdo)
            Sleep(30);                                      // Aguarda 50ms
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);    // Solta o mouse (botão esquerdo)

            keybd_event(VK_SHIFT, 0, KEYEVENTF_KEYUP, 0);// Solta Shift
            Sleep(100);                                  // Tempo entre os "cliques"
            */
        } else {
            Sleep(100);
        }
    }

    // Aguarda as threads terminarem
    WaitForSingleObject(hThreadShift, INFINITE);
    WaitForSingleObject(hThreadShift1, INFINITE);
    WaitForSingleObject(hThreadShift2, INFINITE);
    // WaitForSingleObject(hThreadClick, INFINITE);


    CloseHandle(hThreadShift);
    CloseHandle(hThreadShift1);
    CloseHandle(hThreadShift2);
    // CloseHandle(hThreadClick);

    return 0;
}
