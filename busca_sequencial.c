#include <stdio.h>
#include <string.h>


void limparCPF(char origem[], char destino[]) {
    int i, j = 0;

    for (i = 0; origem[i] != '\0'; i++) {
        if (origem[i] >= '0' && origem[i] <= '9') {
            if (j < 11) {  
                destino[j++] = origem[i];
            }
        } //essa função vai "limpar" o cpf, remover -, ., .
    }

    destino[j] = '\0';
}

int main() {
    FILE *arquivo;
    char linha[200];
    int id;
    long long matricula;
    char nome[50], email[50];
    char cpfArquivo[30];
    char cpfDigitado[30];
    char cpfLimpo[12];      //cpf digitado sem pontuacao
    char cpfCSVLimpo[12];   //cpf do arquivo sem pontuacao
    int encontrou = 0;
    int valido, i;

    do {
        valido = 1;

        printf("Insira um CPF para realizar a busca:\n");
        scanf(" %29[^\n]", cpfDigitado);

        //verifica se ele so usou numeros tracos pontos ou espacos
        for (i = 0; cpfDigitado[i] != '\0'; i++) {
            if (!((cpfDigitado[i] >= '0' && cpfDigitado[i] <= '9') ||
                  cpfDigitado[i] == '.' ||
                  cpfDigitado[i] == '-' ||
                  cpfDigitado[i] == ' ')) {
                printf("Erro: CPF deve conter apenas numeros, pontos, tracos ou espacos.\n\n");
                valido = 0;
                break;
            }
        }

        //chama a funcao pra limpar o cpf
        if (valido) {
            limparCPF(cpfDigitado, cpfLimpo);

            if (strlen(cpfLimpo) != 11) {
                printf("Erro: O CPF deve ter 11 digitos.\n\n");
                valido = 0;
            }
        }

    } while (!valido);

    arquivo = fopen("dados.csv", "r");

    if (arquivo == NULL) {
        printf("Erro: arquivo dados.csv nao encontrado.\n");
        return 1;
    }

    //pula o inicio
    fgets(linha, sizeof(linha), arquivo);

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (sscanf(linha, "%d,%49[^,],%lld,%49[^,],%29s",
                   &id, nome, &matricula, email, cpfArquivo) == 5) {

            //remove quebra de linha se existir
            email[strcspn(email, "\n")] = '\0';
            cpfArquivo[strcspn(cpfArquivo, "\n")] = '\0';

            //limpa o cpf
            limparCPF(cpfArquivo, cpfCSVLimpo);

            //compara os cpf's limpos
            if (strcmp(cpfCSVLimpo, cpfLimpo) == 0) {
                printf("\nAluno(a) encontrado!\n\n");
                printf("Posicao: %d\n", id);
                printf("Nome: %s\n", nome);
                printf("CPF: %s\n", cpfArquivo);
                printf("Matricula: %lld\n", matricula);
                printf("Email: %s\n", email);
                encontrou = 1;
                break;
            }
        }
    }

    if (!encontrou) {
        printf("Nao foi encontrada nenhuma correspondencia.\n");
    }

    fclose(arquivo);
    return 0;
}