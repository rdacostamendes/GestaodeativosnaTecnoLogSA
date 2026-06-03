#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura do item
typedef struct {
    char nome[50];
    int quantidade;
    float preco;
} Item;

// Função para ler números inteiros com segurança
int lerInteiroSeguro() {
    int valor;
    char buffer[100];
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (sscanf(buffer, "%d", &valor) == 1) {
            return valor;
        }
        printf("Entrada invalida! Por favor, digite apenas numeros: ");
    }
}

// Função para ler valores decimais (preço) com segurança
float lerFloatSeguro() {
    float valor;
    char buffer[100];
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (sscanf(buffer, "%f", &valor) == 1) {
            return valor;
        }
        printf("Entrada invalida! Por favor, digite apenas numeros ou decimais: ");
    }
}

// Função para calcular o estoque (usando aritmética de ponteiros)
float calcularTotalEstoque(Item *estoque, int total_itens) {
    float valorTotal = 0.0;
    for(int i = 0; i < total_itens; i++) {
        valorTotal += (estoque + i)->quantidade * (estoque + i)->preco;
    }
    return valorTotal;
}

int main() {
    int opcao;
    Item *estoque = NULL; 
    int total_itens = 0;  

    do {
        printf("\n========================================\n");
        printf("       MODULO ERP - TECNOLOG S.A.       \n");
        printf("========================================\n");
        printf("1. Cadastrar novos produtos\n");
        printf("2. Ver estoque atual\n");
        printf("3. Calcular balanco patrimonial (Valor Total)\n");
        printf("4. Como funciona o sistema\n");
        printf("5. Sair do sistema\n");
        printf("Escolha uma opcao: ");
        opcao = lerInteiroSeguro();

        switch(opcao) {
            case 1: {
                printf("\nQuantos tipos de mercadorias deseja cadastrar agora? ");
                int qtd_desejada = lerInteiroSeguro();

                if (qtd_desejada <= 0) {
                    printf("Quantidade invalida. Retornando ao menu...\n");
                    break;
                }

                Item *temp = (Item *)realloc(estoque, (total_itens + qtd_desejada) * sizeof(Item));
                if (temp == NULL) {
                    printf("Erro de alocacao de memoria!\n");
                    break;
                }
                estoque = temp;

                int itens_adicionados = 0;

                for (int i = 0; i < qtd_desejada; i++) {
                    printf("\n--- Cadastro %d de %d (ou digite 'SAIR' para encerrar) ---\n", i + 1, qtd_desejada);
                    printf("Nome da mercadoria: ");
                    
                    char nomeTemp[50];
                    fgets(nomeTemp, sizeof(nomeTemp), stdin);
                    nomeTemp[strcspn(nomeTemp, "\n")] = '\0'; 

                    if (strcmp(nomeTemp, "SAIR") == 0 || strcmp(nomeTemp, "sair") == 0) {
                        printf("\n>>> Cadastro interrompido. %d item(ns) adicionado(s) nesta rodada. <<<\n", itens_adicionados);
                        break; 
                    }

                    strcpy((estoque + total_itens + itens_adicionados)->nome, nomeTemp);

                    printf("Quantidade em unidades: ");
                    (estoque + total_itens + itens_adicionados)->quantidade = lerInteiroSeguro();

                    printf("Preco unitario (R$): ");
                    (estoque + total_itens + itens_adicionados)->preco = lerFloatSeguro();

                    itens_adicionados++;
                }

                total_itens += itens_adicionados;

                if (itens_adicionados < qtd_desejada) {
                    if (total_itens == 0) {
                        free(estoque);
                        estoque = NULL;
                    } else {
                        estoque = (Item *)realloc(estoque, total_itens * sizeof(Item));
                    }
                }
                break;
            }

            case 2: {
                printf("\n--- ESTOQUE ATUAL ---\n");
                if (total_itens == 0) {
                    printf("Nenhum item cadastrado no momento.\n");
                } else {
                    for(int i = 0; i < total_itens; i++) {
                        // Linha atualizada para exibir o subtotal de cada item
                        printf("%s: %d unidades | R$ %.2f cada (total R$%.2f)\n", 
                               (estoque + i)->nome, 
                               (estoque + i)->quantidade, 
                               (estoque + i)->preco,
                               (estoque + i)->quantidade * (estoque + i)->preco);
                    }
                }
                break;
            }

            case 3: {
                if (total_itens == 0) {
                    printf("\nEstoque vazio. Total: R$ 0.00\n");
                } else {
                    float montanteFinal = calcularTotalEstoque(estoque, total_itens);
                    printf("\n----------------------------------------\n");
                    printf("Resultado: R$ %.2f de valor total em estoque.\n", montanteFinal);
                    printf("----------------------------------------\n");
                }
                break;
            }

            case 4: {
                printf("\n--- COMO FUNCIONA ---\n");
                printf("Este sistema gerencia o inventario da TecnoLog S.A.\n");
                printf("- Use a Opcao 1 para registrar novos itens. Voce pode digitar 'SAIR' a qualquer momento no nome do produto para interromper o processo.\n");
                printf("- Os dados sao alocados dinamicamente na memoria RAM para economizar recursos.\n");
                printf("- O sistema bloqueia letras quando se espera numeros (prevencao de bugs).\n");
                break;
            }

            case 5: {
                printf("\nEncerrando o sistema ERP. Liberando memoria...\n");
                break;
            }

            default:
                printf("\nOpcao invalida. Tente novamente.\n");
        }

    } while(opcao != 5);

    if (estoque != NULL) {
        free(estoque);
    }

    return 0;
}