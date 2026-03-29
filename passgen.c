#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <sys/random.h>
#include <stdint.h>
#include <limits.h>

uint32_t random_index(uint32_t n){
        uint32_t r;
        uint32_t limit =(UINT32_MAX/n)*n;
        do{
        getrandom(&r,sizeof(r),0);
        }while(r>=limit);
        return r%n;
}

char*createpass(){
        char minuscules[]="abcdefghijklmnopqrstuvwxyz";
        char majuscules[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        char nombre[]="0123456789";
        char special[]="!@#$%^&*()_+-=[]{}<>?";
        char all[]="abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+-=[]{}<>?";
        char* password= calloc(17,1);
        if(!password) return NULL;

        password[0]=minuscules[random_index(26)];
        password[1]=majuscules[random_index(26)];
        password[2]=nombre[random_index(10)];
        password[3]=special[random_index(21)];
        for (size_t i =4;i<16;i++){
        password[i]=all[random_index(83)];
        }
        password[16]='\0';
        return password;
}

char* shufflepass(char* password){
        if(!password)return NULL;
        size_t longueur=strlen(password);
        for (size_t i=longueur-1; i>0 ;i--){
        size_t j=random_index(i+1);
        char c1=password[i];
        password[i]=password[j];
        password[j]=c1;
        }
        return password;
}


int main(void){
        char* secret =shufflepass(createpass());
        printf("Votre mot de passe est en cours de création\n");
        if(!secret){
        printf("Allocation échoué");
        return 1;
        }
        else printf("Voici votre mot de passe ne le communiqué à personne: %s\n",secret);
        free(secret);
        return 0;
}