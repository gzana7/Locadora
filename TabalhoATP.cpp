#include <stdio.h>
#include <stdlib.h>
#include <conio2.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

/*nome:
Gabriel Zana
Guilherme Dantas 
Pedro Carro
*/

struct Clientes{
	char cpf[14], Nome[40], Tel[10], Status;
};

struct Locacoes{
	char cpf[14], Status;
	int CodCar, QtdeDias;
	float Valor;
};

struct Carros{
	int CodCar;
	char Modelo[15], Categoria[15], Status;
	float Diaria;
};

void CriarArquivos (void){
	FILE *PtrArq;
	
	PtrArq = fopen("Clientes.dat", "ab");
	fclose(PtrArq);
	
	PtrArq = fopen("Locacoes.dat", "ab");
	fclose(PtrArq);
	
	PtrArq = fopen("Carros.dat", "ab");
	fclose(PtrArq);
}

char Menu(void){
	char op;
	
	textcolor(9);
	textbackground(15); 
	gotoxy(30,3);	
	printf("# # # M E N U # # #\n\n");
	textcolor(15);
	textbackground(0); 
	gotoxy(10,6);
	printf("[A] Cadastro\n");
	textcolor(12);
	gotoxy(10,7);
	printf("[B] Exclusao\n");
	textcolor(13); 
	gotoxy(10,8);
	printf("[C] Alteracao\n");
	textcolor(14);
	gotoxy(10,9);
	printf("[D] Listagem\n");
	textcolor(11);
	gotoxy(10,10);
	printf("[E] Listas personalizadas\n");
	textcolor(10);
	gotoxy(10,11);
	printf("[F] Ordenar carros\n");
	textcolor(9);
	gotoxy(10,12);
	printf("[G] Encontrar as locacoes de um cliente especifico\n");
	textcolor(8);
	gotoxy(10,13);
	printf("[ESC] Sair\n");
	textcolor(7);
	gotoxy(10,14);
	printf("Opcao: ");
	op = toupper(getche());
    return op;
}

int BuscaExaCli (char cpf[14], FILE *PtrArq){
	Clientes Cli;
	rewind(PtrArq);
	fread(&Cli, sizeof(Clientes),1,PtrArq);
	while(!feof(PtrArq) && !(strcmp(cpf,Cli.cpf)==0 && Cli.Status=='A'))	
		fread(&Cli, sizeof(Clientes),1,PtrArq);
		
	if(!feof(PtrArq))
		return ftell(PtrArq) - sizeof(Clientes);
	else
		return -1;
}

int BuscaSeqInd (char cpf[14], FILE *PtrArq){
	Clientes Cli;
	rewind(PtrArq);
	fread(&Cli,sizeof(Clientes),1,PtrArq);
	while(!feof(PtrArq) && strcmp(cpf, Cli.cpf) > 0){
		fread(&Cli,sizeof(Clientes),1,PtrArq);
	}
	if(!feof(PtrArq)&&strcmp(cpf,Cli.cpf)==0)
		return ftell(PtrArq)-sizeof(Clientes);
	else
		return -1;
}

int BuscaExaCar (int cod, FILE *PtrArq){
	Carros Car;
	rewind (PtrArq);
	fread(&Car, sizeof(Carros),1,PtrArq);
	while (!feof(PtrArq) && cod != Car.CodCar)
		fread(&Car, sizeof(Carros),1,PtrArq);
		
	if(cod == Car.CodCar)
		return ftell(PtrArq) - sizeof(Carros);
	else
		return -1;
}

void InsertionSort (FILE *PtrArq, Clientes Cli){
		Clientes atual, anterior;
		int j;
		fseek(PtrArq,0,SEEK_END);
		fwrite(&Cli, sizeof(Clientes),1,PtrArq);
		fseek(PtrArq, 0, SEEK_END);
		int tam = ftell(PtrArq);
		int n = tam / sizeof(Clientes);
		if (n>1){
			j = n - 1;
			fseek(PtrArq, j * sizeof(Clientes), SEEK_SET);
			fread(&atual, sizeof(Clientes), 1, PtrArq);
			fseek(PtrArq, (j - 1) * sizeof(Clientes), SEEK_SET);
			fread(&anterior, sizeof(Clientes), 1, PtrArq);
			while (j > 0 && strcmp(anterior.cpf, atual.cpf) > 0) {
    			fseek(PtrArq, j * sizeof(Clientes), SEEK_SET);
    			fwrite(&anterior, sizeof(Clientes), 1, PtrArq);
    			j--;
    			if (j > 0) {
       				fseek(PtrArq, (j - 1) * sizeof(Clientes), SEEK_SET);
       				fread(&anterior, sizeof(Clientes), 1, PtrArq);
   				}
			}	
			fseek(PtrArq, j * sizeof(Clientes), SEEK_SET);
			fwrite(&atual, sizeof(Clientes), 1, PtrArq);
		}
		printf("\nCliente cadastrado com sucesso!");
		getch();
}

void CadCli(void){
	Clientes Cli;
	FILE *PtrArq = fopen ("Clientes.dat", "rb+");
	printf("CPF: ");				
	fflush(stdin);
	gets(Cli.cpf);
	int pos = BuscaExaCli(Cli.cpf, PtrArq);
	if (pos==-1){
		printf("\nNome: ");
		fflush(stdin);
		gets(Cli.Nome);
		printf("\nTelefone: ");
		fflush(stdin);
		gets(Cli.Tel);
		Cli.Status = 'A';
		InsertionSort(PtrArq, Cli);
	}
	else{
		printf("\nCPF ja cadastrado\n");
		getch();
	}
	fclose(PtrArq);
}

void CadCar (void){
				Carros Car;
				FILE *PtrAux = fopen ("Carros.dat", "ab+");
				printf("Codigo do carro: ");
				scanf("%d", &Car.CodCar);
				int pos = BuscaExaCar(Car.CodCar, PtrAux);
				if (pos==-1){
					printf("\nModelo: ");
					fflush(stdin);
					gets(Car.Modelo);
					printf("\nCategoria: ");
					fflush(stdin);
					gets(Car.Categoria);
					printf("\nPreco diaria: ");
					scanf("%f", &Car.Diaria);
					Car.Status = 'A';
					fwrite(&Car,sizeof(Carros),1,PtrAux);
					printf("\nCarro cadastrado com sucesso!\n");
					getch();
				}
				else{
					printf("\nCarro ja cadastrado\n");
					getch();
				}
				fclose(PtrAux);
}

int VerificarCadLoc (char cpf[14], int cod){
	FILE *PtrArq = fopen("Locacoes.dat", "rb");
	Locacoes Loc;
	rewind(PtrArq);
	fread(&Loc,sizeof(Locacoes),1,PtrArq);
	while(!feof(PtrArq)){
		if (strcmp(Loc.cpf,cpf)==0 && Loc.CodCar==cod){
			fclose(PtrArq);
			return -1;
		}
		fread(&Loc,sizeof(Locacoes),1,PtrArq);
	}
	fclose(PtrArq);
	return 1;
}

void CadLoc(void){
				Clientes Cli;
				Carros Car; 
				Locacoes Loc;
				FILE *PtrCar = fopen("Carros.dat", "rb");
				FILE *PtrCli = fopen("Clientes.dat", "rb");
				FILE *PtrLoc = fopen("Locacoes.dat", "ab+");
				printf("CPF do locatario: ");
				fflush(stdin);
				gets(Cli.cpf);
				printf("\nCodigo do carro: ");
				scanf("%d", &Car.CodCar);
				int z = VerificarCadLoc(Cli.cpf, Car.CodCar);
				if (z == 1){
				int pos = BuscaExaCar(Car.CodCar, PtrCar);
				int aux = BuscaExaCli(Cli.cpf, PtrCli);
				if (pos == -1 || aux == -1){
					printf("\nCPF ou Codigo do carro nao encontrado\n");
					getche();
				}
				else{
					printf("\nQuantidade de dias: ");
					scanf("%d", &Loc.QtdeDias);
					fseek(PtrCar, pos, SEEK_SET);
					fread(&Car, sizeof(Carros),1,PtrCar);
					strcpy(Loc.cpf, Cli.cpf);
        			Loc.CodCar = Car.CodCar;
					Loc.Valor = Car.Diaria * Loc.QtdeDias;
					Loc.Status = 'A';
					fwrite(&Loc, sizeof(Locacoes),1,PtrLoc);
					printf("\nLocacao cadastrada!\n");
					getch();
				}
				}
				else{
					printf("\nCpf e carro ja cadastrados na locacao.");
					getch();	
				}
				fclose(PtrCar);
				fclose(PtrLoc);
				fclose(PtrCli);			
}

void Cadastro (void){
	char op;
	int pos, aux, i,j;
	do{
	clrscr();
	textcolor(9);
	textbackground(15); 
	gotoxy(30,1);
	printf("# # # C A D A S T R O # # #\n");
	textcolor(9);
	textbackground(0); 
	printf("[A] Cadastro de cliente\n");
	printf("[B] Cadastro de carro\n");
	printf("[C] Cadastro de locacao\n");
	textcolor(11);
	printf("[ESC] Sair\n");
	textcolor(10);
	printf("Selecione a opcao: ");
	op = toupper(getche());
	clrscr();
	switch (op){
		case'A':{
				CadCli();
				break;
		}
		case'B':{
				CadCar();
				break;
		}
		case'C':{
			 	CadLoc();
				break;
		}
	}
}while(op!=27);
}

void SelectionSort(FILE *PtrArq, int n){
	int i;
	Carros maior, atual;
	for (i=n-1; i>0;i--){
			int posMaior = 0;
            fseek(PtrArq, 0, SEEK_SET);
            fread(&maior, sizeof(Carros), 1, PtrArq);
            for (int j = 1; j <= i; j++) {
                fseek(PtrArq, j * sizeof(Carros), SEEK_SET);
                fread(&atual, sizeof(Carros), 1, PtrArq);
                if (atual.CodCar > maior.CodCar) {
                    maior = atual;
                    posMaior = j;
                }
            }
            Carros ultimo;
            fseek(PtrArq, i * sizeof(Carros), SEEK_SET);
            fread(&ultimo, sizeof(Carros), 1, PtrArq);
            fseek(PtrArq, i * sizeof(Carros), SEEK_SET);
            fwrite(&maior, sizeof(Carros), 1, PtrArq);
            fseek(PtrArq, posMaior * sizeof(Carros), SEEK_SET);
            fwrite(&ultimo, sizeof(Carros), 1, PtrArq);
	}
	printf("\nOrdenado por codigo!");
	getch();
}

void BubbleSort(FILE *PtrArq, int n){
		Carros a, b;
		int i;
		for(i=0; i<n-1;i++){
			for (int j=0; j < n-1-i; j++){
            	fseek(PtrArq, j * sizeof(Carros), SEEK_SET);
            	fread(&a, sizeof(Carros), 1, PtrArq);
            	fread(&b, sizeof(Carros), 1, PtrArq);
            	if (strcmp(a.Modelo, b.Modelo) > 0) {
                	fseek(PtrArq, j * sizeof(Carros), SEEK_SET);
                	fwrite(&b, sizeof(Carros), 1, PtrArq);
                	fwrite(&a, sizeof(Carros), 1, PtrArq);
            	}
			}
		}
		printf("\nOrdenado por modelo!");
		getch();
}

void OrdenarCarro(void){
	int opc, pos,i;
	FILE *PtrArq = fopen("Carros.dat", "rb+");
	fseek(PtrArq,0,SEEK_END);
    int tam = ftell(PtrArq);
    int n = tam/sizeof(Carros);//n= numero de registros
	printf("Ordenar por 1-codigo ou 2-modelo: ");
	scanf("%d", &opc);
	if (opc == 1) {//selection sort
    	SelectionSort(PtrArq, n);
    }
	if (opc == 2) {//bubble sort
		BubbleSort(PtrArq, n);
	} 
	if (opc != 1 && opc != 2)
    	printf("Opção inválida!\n");
	fclose(PtrArq);
}

int BuscaBinaria(FILE *PtrProd, int AuxCod){
	Carros car;
 	int TamCar = sizeof(Carros); // tamanho da estrutura
 	fseek(PtrProd,0,SEEK_END);//PERCORRI ATE A ULTIMA POSIÇAO
 	int TamArq = ftell(PtrProd); // total de bytes que o arquivo possui
 	int totalReg = TamArq / TamCar; //TOTAL DE REGISTROS NO ARQUIVO
 	int inicio = 0;
 	int meio = totalReg / 2;
 	int fim = totalReg - 1;
 	fseek(PtrProd, meio*TamCar, 0); //vou ate o meio do arquivo
 	fread(&car, sizeof(Carros), 1, PtrProd); //leio o codigo que esta no meio do arquivo
 	while (inicio <= fim && car.CodCar != AuxCod){
  		if(AuxCod > car.CodCar)
   			inicio = meio+1;
  		else
   			fim = meio - 1;
  		meio = (inicio + fim) / 2;
  		fseek(PtrProd, meio*TamCar, 0); //vou ate a nova posiçao
  		fread(&car, sizeof(Carros), 1, PtrProd);//leio o novo registro
 	}
 	if (AuxCod == car.CodCar)
  		return meio;
 	else
  		return -1;
}

int BuscaSentinela(FILE *PtrCli, char AuxCpf[14]) {
    Clientes Cli;
    int pos = 0;
    rewind(PtrCli);
    while (fread(&Cli, sizeof(Clientes), 1, PtrCli) == 1) {
        if (strcmp(Cli.cpf, AuxCpf) == 0 && Cli.Status != 'I') {
            return pos; 
        }
        pos++;
    }
    return -1; 
}

int BuscaLocacao (int AuxCod, char AuxCpf[14], FILE *PtrProd){
	Locacoes loc;
	rewind (PtrProd);
	fread(&loc, sizeof(Locacoes),1,PtrProd);
	while (!feof(PtrProd) && (AuxCod != loc.CodCar || strcmp(AuxCpf,loc.cpf)!=0))
		fread(&loc, sizeof(Locacoes),1,PtrProd);
	if(feof(PtrProd))
		return -1;
	else
		return ftell(PtrProd) - sizeof(Locacoes);
}

int VerifCliA(char cod[14]){
	Locacoes Loc;
	FILE *PtrArq = fopen("Locacoes.dat","rb");
	rewind(PtrArq);
	fread(&Loc, sizeof(Locacoes),1,PtrArq);
	while(!feof(PtrArq)){
		if (strcmp(Loc.cpf,cod)==0){
			fclose(PtrArq);
			return 1;
		}
		fread(&Loc, sizeof(Locacoes),1,PtrArq);
	}
	fclose(PtrArq);
	return -1;
}

void ExcCli(void){
			Clientes Cli;
			int pos;
			char AuxCpf[14];
			FILE *PtrProd = fopen("Clientes.dat", "rb+");
			clrscr();
			textcolor(9);
			textbackground(15); 
			gotoxy(30,1);
			printf("# # # Exclusao pelo Cpf # # #\n");
			textbackground(0); 
			if (PtrProd == NULL)
				printf("\nErro de abertura!\n");
			else
			{
				printf("\nCpf a Excluir: \n");
				fflush(stdin);
				gets(AuxCpf);
				int z = VerifCliA(AuxCpf);
				if (z == -1){
				
				if (strcmp(AuxCpf,"0") != 0){
					pos = BuscaSentinela(PtrProd,AuxCpf);
					if (pos==-1){
						printf("\nCpf nao encontrado!\n");
						fclose(PtrProd);
					}	
					else{
						fseek(PtrProd, pos * sizeof(Clientes), 0);
						fread(&Cli, sizeof(Clientes), 1, PtrProd);
						printf("\n*** Detalhes do Cliente ***\n");
						printf("Cpf: %s\n",Cli.cpf);
						printf("Nome: %s\n",Cli.Nome);
						printf("Telefone: %s\n",Cli.Tel);
						printf("Status: %c\n", Cli.Status);
						printf("\nConfirma Exclusao (S/N)?");
						if (toupper(getche())=='S'){
							fseek(PtrProd, pos * sizeof(Clientes), 0);
							Cli.Status= 'I';
							fseek(PtrProd, pos * sizeof(Clientes), 0);
							fwrite(&Cli, sizeof(Clientes), 1, PtrProd);
							printf("\nCliente excluida com sucesso!!\n");
							fclose(PtrProd);
						}
						else 
							fclose(PtrProd);
					}
				}
				else 
					fclose(PtrProd);
				}
				else
					printf("\nCliente com locacoes registradas, exclua as locacoes primeiro.");
			}
			getch();
}

int VerifLoc(int cod){
	Locacoes Loc;
	FILE *PtrArq = fopen("Locacoes.dat","rb");
	rewind(PtrArq);
	fread(&Loc, sizeof(Locacoes),1,PtrArq);
	while(!feof(PtrArq)){
		if (Loc.CodCar == cod){
			fclose(PtrArq);	
			return 1;
		}
		fread(&Loc, sizeof(Locacoes),1,PtrArq);
	}
	fclose(PtrArq);
	return -1;
}

void ExcCar(void){
					Carros car;
					int pos,AuxCod;
					FILE *PtrProd = fopen("Carros.dat", "rb+");
					clrscr();
					textcolor(9);
					textbackground(15); 
					gotoxy(30,1);
					printf("# # # Exclusao de Carro # # #\n");
					textbackground(0); 					
					if (PtrProd == NULL)
						printf("\nErro de abertura!\n");
					else{
						printf("\nCod do Carro a Excluir:\n ");
						scanf("%d",&AuxCod);
						int w = VerifLoc(AuxCod);
						if (w == -1){
							if (AuxCod > 0){																							
								pos = BuscaBinaria(PtrProd,AuxCod);
								if (pos==-1){
									printf("\nCarro nao encontrado!\n");
									fclose(PtrProd);
								}	
								else{
									fseek(PtrProd, pos * sizeof(Carros), 0);
									fread(&car, sizeof(Carros), 1, PtrProd);
									printf("\n*** Detalhes do Carro ***\n");
									printf("Codigo: %d\n",car.CodCar);
									printf("Categoria: %s\n",car.Categoria);
									printf("Modelo: %s\n",car.Modelo);
									printf("Diaria: R$ %.2f \n",car.Diaria);
									printf("\nConfirma Exclusao (S/N)?");
									if (toupper(getche())=='S'){
										fseek(PtrProd, pos * sizeof(Carros), 0);
										car.Status= 'I';
										fseek(PtrProd, pos * sizeof(Carros), 0);
										fwrite(&car, sizeof(Carros), 1, PtrProd);
										printf("\nCarro excluida com sucesso!!\n");
										fclose(PtrProd);
									}
									else 
										fclose(PtrProd);
								}
							}
							else 
								fclose(PtrProd);
						}
						else
							printf("\nCarro com locacoes registradas, exclua as locacoes primeiro.");
					}
					getch();
}

void ExcLoc(){
				Locacoes Loc;
				int pos,AuxCod;
				char AuxCpf[14];
				FILE *PtrProd = fopen("Locacoes.dat", "rb+");
				clrscr();
				textcolor(9);
				textbackground(15); 
				gotoxy(30,1);
				printf("# # # Exclusao de Locacoes # # #\n");
				textbackground(0); 
				if (PtrProd == NULL)
					printf("\nErro de abertura!\n");
				else{
					printf("\nCpf da pessoa para Excluir:\n ");
					fflush(stdin);
					gets(AuxCpf);
					printf("\nCodigo do Carro para Excluir:\n");
					scanf("%d",&AuxCod);
					if (strlen(AuxCpf) > 0){																							
						pos = BuscaLocacao (AuxCod,AuxCpf, PtrProd);
						if (pos==-1){
							printf("\nLocacao nao encontrada!\n");
							fclose(PtrProd);
						}	
						else{
							fseek(PtrProd, pos * sizeof(Locacoes), SEEK_SET);
							fread(&Loc, sizeof(Locacoes), 1, PtrProd);
							printf("\n*** Detalhes da locacao ***\n");
							printf("Codigo: %d\n",Loc.CodCar);
							printf("Cpf: %s\n",Loc.cpf);
							printf("Dias: %d\n",Loc.QtdeDias);
							printf("Valor: R$ %.2f \n",Loc.Valor);
							printf("\nConfirma Exclusao (S/N)?");
							if (toupper(getche())=='S'){
								fseek(PtrProd, pos * sizeof(Locacoes), SEEK_SET);
								Loc.Status= 'I';
								fseek(PtrProd, pos * sizeof(Locacoes), 0);
								fwrite(&Loc, sizeof(Locacoes), 1, PtrProd);
								printf("\nLocacao excluida com sucesso!!\n");
								fclose(PtrProd);
							}
							else 
								fclose(PtrProd);
						}
					}
					else 
						fclose(PtrProd);
				}
				getch();
}

void Exclusao(void){
	char op;
	do{
	int pos, aux, i, n=0;
	clrscr();
	textcolor(9);
	textbackground(15); 
	gotoxy(30,1);
	printf("# # # EXCLUSAO # # #\n");
	textbackground(0); 
	textcolor(12);
	printf("[A] Exclusao de Cliente\n");
	textcolor(12);
	printf("[B] Exclusao de Carro\n");
	textcolor(12);
	printf("[C] Exclusao de Locacao\n");
	textcolor(14);
	printf("[ESC] Sair\n");
	textcolor(9);
	printf("Selecione a opcao: ");
	op = toupper(getche());
	clrscr();
	switch (op){
		case'A':{
			ExcCli();
			break;
		}
		case'B':{
			ExcCar();	
			break;
		}
		case 'C':{
			ExcLoc();			
			break;
		}
	}
}while(op!=27);
}

void AltCli(void){
			FILE *PtrCli = fopen("Clientes.dat", "rb+");
			Clientes Cli;
			printf("CPF do cliente a ser alterado: ");
    		fflush(stdin);
    		gets(Cli.cpf);
    		int pos = BuscaSeqInd(Cli.cpf, PtrCli);
    		if (pos == -1) 
        		printf("\nCliente nao encontrado\n"); 
			else {
        		fseek(PtrCli, pos * sizeof(Clientes), SEEK_SET);
        		fread(&Cli, sizeof(Clientes), 1, PtrCli);
				printf("\nNome: %s\n", Cli.Nome);
				printf("Telefone: %s\n", Cli.Tel);
				printf("Deseja alterar (S/N) ?");
				int aux = toupper(getche());
				if (aux == 'S'){
        			printf("\nNovo nome: ");
        			fflush(stdin);
        			gets(Cli.Nome);
        			printf("\nNovo telefone: ");
        			fflush(stdin);
        			gets(Cli.Tel);
        			printf("\nNovo CPF: ");
        			fflush(stdin);
        			gets(Cli.cpf);
        			fseek(PtrCli, pos * sizeof(Clientes), SEEK_SET);
        			fwrite(&Cli, sizeof(Clientes), 1, PtrCli);
        			printf("\nAlteracao feita com sucesso!\n");
				}
    		}
    		fclose(PtrCli);
}

void AltCar(void){
				 FILE *PtrCar = fopen("Carros.dat", "rb+");
				 Carros Car;
				 printf("Codigo do carro a ser alterado: \n");
				 scanf("%d", &Car.CodCar);
				 int pos = BuscaExaCar(Car.CodCar, PtrCar);
				 if (pos == -1)
				 	printf("\nCarro nao encontrado\n");
				 else{
				 	fseek(PtrCar,pos,SEEK_SET);
				 	fread(&Car,sizeof(Carros),1,PtrCar);
				 	printf("\nModelo: %s", Car.Modelo);
				 	printf("\nCategoria: %s", Car.Categoria);
				 	printf("\nPreco diaria: %.2f\n", Car.Diaria);
					printf("Deseja alterar (S/N) ?");
					int aux = toupper(getche());
					if (aux == 'S'){
						printf("\nNovo modelo: ");
						fflush(stdin);
						gets(Car.Modelo);
						printf("\nNova categoria: ");
						fflush(stdin);
						gets(Car.Categoria);
						printf("\nNovo preco diaria: ");
						scanf("%f", &Car.Diaria);
						fseek(PtrCar,pos,SEEK_SET);
				 		fwrite(&Car,sizeof(Carros),1,PtrCar);
				 		printf("\nAlteracao feita com sucesso!\n");
					}
					
				 }
				 getch();
				 fclose(PtrCar);
}
 
void AltLoc (void){
			FILE *PtrCar = fopen("Carros.dat", "rb+");
			FILE *PtrCli = fopen("Clientes.dat", "rb+");
			FILE *PtrLoc = fopen("Locacoes.dat", "rb+");
			Carros Car;
			Clientes Cli;
			Locacoes Loc;
			printf("CPF do cliente a ser alterado: ");
    		fflush(stdin);
    		gets(Cli.cpf);
    		printf("\nCodigo do carro a ser alterado: \n");
			scanf("%d", &Car.CodCar);
			int flag = BuscaExaCar(Car.CodCar,PtrCar);
    		int pos = BuscaSeqInd(Cli.cpf, PtrCli);
    		if (pos == -1 || flag == -1) 
        		printf("\nLocacao nao encontrada\n"); 
			else{
				int Busca = BuscaLocacao(Car.CodCar,Cli.cpf,PtrLoc);
        		fseek(PtrLoc, Busca, SEEK_SET);
        		fread(&Loc, sizeof(Locacoes), 1, PtrLoc);
				printf("\nCpf: %s\n", Loc.cpf);
				printf("Codigo Do Carro: %d\n", Loc.CodCar);
				printf("Valor Da Locacao: %.2f\n", Loc.Valor);
				printf("Quantidade de Dias: %d\n", Loc.QtdeDias);
				printf("Deseja alterar (S/N) ?");
				char aux;
				aux = toupper(getche());
				if (aux == 'S'){
        			printf("\nNovo Cpf: ");
        			fflush(stdin);
        			gets(Loc.cpf);
        			printf("\nNovo Codigo Carro: ");
        			scanf("%d", &Loc.CodCar);
        			printf("\nNova Quantidade de dias: ");
        			scanf("%d", &Loc.QtdeDias);
        			fseek(PtrCar,flag,SEEK_SET);
        			fread(&Car,sizeof(Carros),1,PtrCar);
        			Loc.Valor = Loc.QtdeDias * Car.Diaria;
        			int a = BuscaExaCar(Loc.CodCar,PtrCar);
        			int b = BuscaSeqInd(Loc.cpf, PtrCli);
        			int c = BuscaLocacao(Loc.CodCar,Loc.cpf,PtrLoc);
        			if (a != -1 && b != -1 && c == -1){
        				fseek(PtrLoc, Busca, SEEK_SET);
        				fwrite(&Loc, sizeof(Locacoes), 1, PtrLoc);
        				printf("\nAlteracao feita com sucesso!\n");
        			}
        			else
        				printf("\nAlteracao nao pode ser concluida");
				}
				getch();
			}
			fclose(PtrCar);
			fclose(PtrCli);
			fclose(PtrLoc);
}

void Alteracao(void){
	char op;
	do{
	clrscr();
	textcolor(9);
	textbackground(15); 
	gotoxy(30,1);
	printf("# # # Alteracao de informacao # # #\n");
	textcolor(14);
	textbackground(0); 
	printf("[A] Cliente\n");
	textcolor(10);
	printf("[B] Carro\n");
	textcolor(13);
	printf("[C] Locacao\n");
	textcolor(12);
	printf("[ESC] Sair\n");
	textcolor(11);
	printf("Escolha a opcao: ");
	op = toupper(getche());
	clrscr();
	switch(op){
		case 'A': {
			AltCli();
    		break;
		}
		case 'B':
			AltCar();
			break;
		
		case 'C':{
			AltLoc();
		    break;	
		}
	}
}while(op!=27);
}

void ListagemCarros(void){
	Carros Car;
	FILE *PtrCar = fopen("Carros.dat", "rb");
	fseek(PtrCar,0,0);
	fread(&Car,sizeof(Carros),1,PtrCar);
	while (!feof(PtrCar)){
		if(Car.Status != 'I')
			printf("\nCategoria: %s \n Codigo do Carro: %d \n Diaria: %.2f \n Modelo: %s\n",Car.Categoria, Car.CodCar, Car.Diaria, Car.Modelo);
		fread(&Car,sizeof(Carros),1,PtrCar);
	}
	fclose(PtrCar);
	getch();
	system("cls");
}

void ListagemCliente(void){
	FILE *PtrCli = fopen("Clientes.dat", "rb");
	Clientes Cli;
	fseek(PtrCli,0,0);
	fread(&Cli,sizeof(Clientes),1,PtrCli);
	while (!feof(PtrCli)){
		if(Cli.Status != 'I')
			printf("\nCpf: %s \nNome: %s \nTelefone: %s\n",Cli.cpf,Cli.Nome,Cli.Tel);
		fread(&Cli,sizeof(Clientes),1,PtrCli);
	}
	fclose(PtrCli);
	getch();
	system("cls");
}

void ListagemLocacao(void){
	FILE *PtrLoc = fopen("Locacoes.dat", "rb");
	Locacoes Loc;
	fseek(PtrLoc,0,0);
	fread(&Loc,sizeof(Locacoes),1,PtrLoc);
	while(!feof(PtrLoc)){
		if(Loc.Status != 'I')
			printf("\nCpf: %s \nCodigo Do Carro: %d\nDias Alugados: %d\nValor: %.2f\n",Loc.cpf,Loc.CodCar,Loc.QtdeDias,Loc.Valor);
		fread(&Loc,sizeof(Locacoes),1,PtrLoc);
	}
	fclose(PtrLoc);
	getch();
	system("cls");
}

void Listagem(void){
	char op;
do{
	Carros Car;
	Clientes Cli;
	Locacoes Loc;
	textcolor(9);
	textbackground(15); 
	gotoxy(30,1);
	printf("# # # Listagem de informacao # # #\n");
	textcolor(13);
	textbackground(0); 
	printf("[A] Clientes\n");
	textcolor(11);
	printf("[B] Carros\n");
	textcolor(10);
	printf("[C] Locacao\n");
	textcolor(9);
	printf("[ESC] Sair\n");
	textcolor(8);
	printf("\nDeseja ver a Lista de qual setor:\n ");
	op = toupper(getche());
	clrscr();
	switch(op){
		case 'A':ListagemCliente();
				 break;

		case 'B':ListagemCarros();
				 break;
			
		case 'C':ListagemLocacao();
				 break;
			
	}
 }while (op!=27);
}

void ListaPersoB(){
	char AuxCar[10];
	FILE *PtrCar = fopen("Carros.dat", "rb");
	Carros Car;
	printf("\nDigite a Categoria do Carro:");
	fflush(stdin);
	gets(AuxCar);
	fseek(PtrCar,0,0);
	fread(&Car,sizeof(Carros),1,PtrCar);
	while(!feof(PtrCar)){
		if(strcmp(AuxCar,Car.Categoria)==0)
			printf("\nCategoria: %s \nCodigo do Carro: %d \nDiaria: %.2f \nModelo: %s\n",Car.Categoria, Car.CodCar, Car.Diaria, Car.Modelo);
		fread(&Car,sizeof(Carros),1,PtrCar);
	}
	getch();
	fclose(PtrCar);
	clrscr();
}

void ListaPersoC(){
	float AuxPreco;
	FILE *PtrLoc = fopen("Locacoes.dat", "rb");
	Locacoes Loc;
	printf("\nDigite o limite do valor do carro:\n");
	scanf("%f",&AuxPreco);
	fseek(PtrLoc,0,0);
	fread(&Loc,sizeof(Locacoes),1,PtrLoc);
	while(!feof(PtrLoc)){
		if(Loc.Valor > AuxPreco )
			printf("\nCpf: %s \n Codigo Do Carro: %d\n Dias Alugados: %d\n Valor: %.2f\n",Loc.cpf,Loc.CodCar,Loc.QtdeDias,Loc.Valor);
		fread(&Loc,sizeof(Locacoes),1,PtrLoc);
	}
	getch();
	fclose(PtrLoc);
	clrscr();
}

void ListaPersoD(){
    char AuxCliente[14];
    int AuxCodCar;
	FILE *PtrCar = fopen("Carros.dat", "rb");
	FILE *PtrCli = fopen("Clientes.dat", "rb");
	FILE *PtrLoc = fopen("Locacoes.dat", "rb");
    Clientes Cli;
    Locacoes Loc;
    Carros Car;
    fseek(PtrCli, 0, 0);
    fread(&Cli, sizeof(Clientes), 1, PtrCli);
    while (!feof(PtrCli))
    {
        strcpy(AuxCliente, Cli.cpf);
        printf("\n\nCpf: %s Nome: %s\n", Cli.cpf, Cli.Nome);

        fseek(PtrLoc, 0, 0);
        fread(&Loc, sizeof(Locacoes), 1, PtrLoc);

        while (!feof(PtrLoc))
        {
            if (strcmp(AuxCliente, Loc.cpf) == 0)
            {
                AuxCodCar = Loc.CodCar;

                fseek(PtrCar, 0, 0);
                fread(&Car, sizeof(Carros), 1, PtrCar);

                while (!feof(PtrCar))
                {
                    if (AuxCodCar == Car.CodCar)
                    {
                        printf("Modelo: %s\nCategoria: %s\nValor: %.2f\n", Car.Modelo, Car.Categoria, Loc.Valor);
                    }

                    fread(&Car, sizeof(Carros), 1, PtrCar); 
                }
            }

            fread(&Loc, sizeof(Locacoes), 1, PtrLoc);
        }

        fread(&Cli, sizeof(Clientes), 1, PtrCli);
    }
	getch();
	fclose(PtrLoc);
	fclose(PtrCli);
	fclose(PtrCar);
	system("cls");
}

void ListPersoA (void){
	Locacoes Loc, aux,temp;
	FILE *PtrLoc = fopen("Locacoes.dat", "rb");
	fseek(PtrLoc,0,SEEK_END);
	int tam = ftell(PtrLoc);
	int n = tam/sizeof(Locacoes);
	rewind(PtrLoc);
	for (int i=0; i < n; i++){
		fseek(PtrLoc, i * sizeof(Locacoes), SEEK_SET);
        fread(&aux, sizeof(Locacoes), 1, PtrLoc);
        int flag = 0;
        fseek(PtrLoc, 0, SEEK_SET);
        for (int j = 0; j < i; j++){
            fread(&temp, sizeof(Locacoes), 1, PtrLoc);
            if (strcmp(temp.cpf, aux.cpf) == 0)
                flag = 1;
        }
        if (flag != 1){
        	int cont = 0;
			rewind(PtrLoc);
        	while (fread(&Loc, sizeof(Locacoes), 1, PtrLoc) == 1) {
            	if (strcmp(Loc.cpf, aux.cpf) == 0)
                	cont++;
        	}
        	if (cont >= 3){
           		printf("\nCPF: %s tem %d locacoes:\n", aux.cpf, cont);
            	rewind(PtrLoc);
            	while (fread(&Loc, sizeof(Locacoes), 1, PtrLoc) == 1) {
                	if (strcmp(Loc.cpf, aux.cpf) == 0){
                    	printf("\nCpf: %s", Loc.cpf);
                    	printf("\nCodigo Do Carro: %d", Loc.CodCar);
                    	printf("\nDias Alugados: %d", Loc.QtdeDias);
                    	printf("\nValor: %.2f\n", Loc.Valor);
                	}
            	}
        	}
        }
    }
    fclose(PtrLoc);
    getch();
    system("cls");
}

void ListaPersonalizada(void){
char op;
do{
	clrscr();
	textcolor(9);
	textbackground(15); 
	gotoxy(30,1);
	printf("# # # Listagem de informacao Personalizada # # #\n");
	textcolor(14);
	textbackground(0); 
	printf("[A]-Listar todos os clientes que realizaram mais de 3 locacoes.\n");
	textcolor(13);
	printf("[B]-Listar todos os carros de uma categoria\n" );
	textcolor(11); 
	printf("[C]-Mostrar as locacoes cujo valor total seja maior que um limite informado.\n");
	textcolor(10);
	printf("[D]-Relatorio completo: para cada cliente, mostrar todas as locacoes com dados do carro e valor\n");
	textcolor(12);
	printf("[ESC] Sair");
	textcolor(9);
	printf("\nDeseja ver qual Lista: ");
	op = toupper(getche());	
	printf("\n");
	switch(op)
	{
		case 'A':ListPersoA();
		         break;
		
	
		case 'B':ListaPersoB();
			     break;
		
		
		case 'C':ListaPersoC();
			     break;

		
		case 'D':ListaPersoD();
	             break;
		
	}
 }while(op!=27);
}

int BuscaBinCpf(char cpf[14], FILE *PtrArq){
	Locacoes Loc;
	fseek(PtrArq,0,SEEK_END);
	int tam = ftell(PtrArq);
	int Reg = tam/sizeof(Locacoes);
	int inicio =0;
	int meio= Reg/2;
	int fim = Reg-1;
	fseek(PtrArq, meio*sizeof(Locacoes),SEEK_SET);
	fread(&Loc,sizeof(Locacoes),1,PtrArq);
	while (inicio<=fim && strcmp(Loc.cpf,cpf)!=0){
		if (strcmp(Loc.cpf,cpf)>0)
			fim = meio-1;
		else
			inicio = meio + 1;
		meio = (inicio+fim)/2;
		fseek(PtrArq,meio*sizeof(Locacoes),SEEK_SET);
		fread(&Loc,sizeof(Locacoes),1,PtrArq);
	}
	if (strcmp(Loc.cpf,cpf)==0)
		return meio;
	else
		return -1;
}

void ExibeLocCli(FILE *PtrArq, int posIni, char cpf[14]) {
    Locacoes L;
    int pos = posIni;
    while (pos > 0 && fseek(PtrArq, (pos - 1) * sizeof(Locacoes), SEEK_SET) == 0 && 
	fread(&L, sizeof(Locacoes), 1, PtrArq) == 1 && strcmp(L.cpf, cpf) == 0)
        pos--;
    fseek(PtrArq, pos * sizeof(Locacoes), SEEK_SET);
    while (fread(&L, sizeof(Locacoes), 1, PtrArq) == 1 && strcmp(L.cpf, cpf) == 0){
        printf("\nCarro: %d", L.CodCar);
        printf("\nDias: %d", L.QtdeDias);
        printf("\nValor: %.2f", L.Valor);
        printf("\nStatus: %c\n", L.Status);
        pos++;
        fseek(PtrArq, pos * sizeof(Locacoes), SEEK_SET);
    }
    getch();
}

void LocCliEsp (void){
	Clientes Cli;
	int p;
	Locacoes Loc, ant, dep;
	FILE *PtrCli = fopen("Clientes.dat","rb");
	FILE *PtrArq = fopen("Locacoes.dat","rb+");
	int pos;
	printf("CPF do cliente a pesquisar as locacoes: ");
	fflush(stdin);
	gets(Cli.cpf);
	pos = BuscaExaCli(Cli.cpf, PtrCli);
	if (pos==-1)
		printf("\nCliente nao encontrado.");
	else{
		fseek(PtrArq,0,SEEK_END);
		int tam = ftell(PtrArq);
		int n = tam/sizeof(Locacoes);
		int j=n-1;
		rewind(PtrArq);
		for (int i=0; i<n-1;i++){
			for(j=0; j<n-i-1;j++){
				fseek(PtrArq, j*sizeof(Locacoes),SEEK_SET);
				fread(&ant,sizeof(Locacoes),1,PtrArq);
				fread(&dep,sizeof(Locacoes),1,PtrArq);
				if (strcmp(ant.cpf,dep.cpf) > 0){
					fseek(PtrArq, j*sizeof(Locacoes),SEEK_SET);
					fwrite(&dep,sizeof(Locacoes),1,PtrArq);
					fwrite(&ant,sizeof(Locacoes),1,PtrArq);
				}
			}
		}
		p = BuscaBinCpf(Cli.cpf, PtrArq);
		if (p ==-1)
			printf("\nNenhuma locacao encontrada");
		else
			ExibeLocCli(PtrArq, p, Cli.cpf);
	}
	system("cls");
	fclose(PtrArq);
	fclose(PtrCli);
}

void ExcFis(void){
	Carros Car;
	Clientes Cli;
	Locacoes Loc;
	FILE *PtrCar = fopen ("Carros.dat", "rb");
	FILE *PtrCli = fopen ("Clientes.dat", "rb");
	FILE *PtrLoc = fopen ("Locacoes.dat", "rb");
	FILE *PtrTempCar = fopen("TempCar.dat","wb");
	FILE *PtrTempCli = fopen("TempCli.dat","wb");
	FILE *PtrTempLoc = fopen("TempLoc.dat","wb");
	rewind(PtrCar);
	fread(&Car,sizeof(Carros),1,PtrCar);
	while(!feof(PtrCar)){
		if (Car.Status != 'I'){
			fwrite(&Car,sizeof(Carros),1,PtrTempCar);
		}
		fread(&Car,sizeof(Carros),1,PtrCar);
	}
	fclose(PtrTempCar);
	fclose(PtrCar);
	remove("Carros.dat");
	rename("TempCar.dat","Carros.dat");	
	rewind(PtrCli);
	fread(&Cli,sizeof(Clientes),1,PtrCli);
	while(!feof(PtrCli)){
		if (Cli.Status != 'I'){
			fwrite(&Cli,sizeof(Clientes),1,PtrTempCli);
		}
		fread(&Cli,sizeof(Clientes),1,PtrCli);
	}
	fclose(PtrTempCli);
	fclose(PtrCli);
	remove("Clientes.dat");
	rename("TempCli.dat","Clientes.dat");	
	rewind(PtrLoc);
	fread(&Loc,sizeof(Locacoes),1,PtrLoc);
	while(!feof(PtrLoc)){
		if (Loc.Status != 'I'){
			fwrite(&Loc,sizeof(Locacoes),1,PtrTempLoc);
		}
		fread(&Loc,sizeof(Locacoes),1,PtrLoc);
	}
	fclose(PtrLoc);
	fclose(PtrTempLoc);
	remove("Locacoes.dat");
	rename("TempLoc.dat","Locacoes.dat");	
}

void Moldura(int CI,int LI,int CF,int LF,int CorT,int CorF){
    int i;
    textcolor(CorT);
    textbackground(CorF);
    gotoxy(CI,LI);
    printf("%c",201);
    gotoxy(CF,LI);
    printf("%c",187);
    gotoxy(CI,LF);
    printf("%c",200);
    gotoxy(CF,LF);
    printf("%c",188);
    for(i=CI+1; i<CF; i++){
        gotoxy(i,LI);
        printf("%c",205);
        gotoxy(i,LF);
        printf("%c",205);
    }
    for(i=LI+1; i<LF; i++){
        gotoxy(CI,i);
        printf("%c",186);
        gotoxy(CF,i);
        printf("%c",186);
    }
    textcolor(7);
    textbackground(0);
}

int main (void){
 	char opcao;
 	CriarArquivos();
 	do{
 		Moldura(1,1,80,25,2,7);
		opcao = Menu();
 		system("cls");
 		switch (opcao){
 			case 'A': Cadastro();
			 		  break;
 			case 'B': Exclusao();
			 		  break;
 			case 'C': Alteracao();
			 		  break;
 			case 'D': Listagem();
			 		  break;
 			case 'E': ListaPersonalizada();
			 		  break;
			case 'F': OrdenarCarro();
					  break;
			case 'G': LocCliEsp();
					  break;
 		}
 	}while(opcao!= 27);
 	
	ExcFis();
 	return 0;
 }
