#include<cstdio>
#include<cstring>
int niveau(char mot[]){
    if(strcmp(mot, "DEBUG")== 0){
     return 0;   
    }
    if(strcmp(mot, "INFO")==0){
     return 1;   
    }
    if(strcmp(mot, "WARN")==0){
        return 2;
    }
    if(strcmp(mot, "ERROR")==0){
        return 3;
    }
    return -1;
}
int main(){
    char seuil[20];
    char niveauMessage[20];
    char message[100];
    int n;
    int affiches= 0;
    int filtres = 0;
    scanf("%19s", seuil);
    scanf("%d", &n);
    int valeurSeuil = niveau(seuil);
    for (int i=0; i< n; i++){
        scanf("%19s %99s", niveauMessage, message);
         int valeurMessage = niveau(niveauMessage);
    if (valeurSeuil!= -1 && valeurMessage >= valeurSeuil){
        printf("%s %s\n", niveauMessage, message);
        affiches++;
    }else{
        filtres++;
    }
    }
   
    printf("AFFICHES %d\n", affiches);
    printf("FILTRES %d\n", filtres);
    return 0;
}