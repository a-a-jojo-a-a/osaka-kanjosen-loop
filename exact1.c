#include <stdio.h>
#include <stdlib.h>
#define ekisuu 19
#define ex 50

typedef struct eki_nonakami{
        int nextstation;
        int time;
        int accident;
        struct eki_nonakami *next;
} Ekinonakami;

int main(void){
    char *eki[ekisuu] = {"Osaka", "Temma", "Sakuranomiya",
        "Kyobashi","Osakajokoen","Morinomiya","Tamatsukuri",
        "Tsuruhashi","Momodani","Teradacho","Tennoji",
        "Shin-Imamiya","Imamiya","Ashiharabashi","Taisho",
        "Bentencho","Nishi-Kujo","Noda","Fukushima"
    };

    Ekinonakami *station[ex];

    for(int i=0;i<ex;i++){
        station[i] = NULL;
        station[i] = (Ekinonakami *)malloc(sizeof(Ekinonakami));
        station[i]->next = (Ekinonakami *)malloc(sizeof(Ekinonakami));
        station[i]->next->next = NULL;
    }

    for(int i=0;i<ekisuu;i++){
        station[i]->nextstation = i+1;
        if(i == ekisuu-1){
            station[i]->nextstation = 0;
        }
        station[i]->next->nextstation = ekisuu-1;
        if(i > 0){
            station[i]->next->nextstation = i-1;
        }
        station[i]->time = 2;
        station[i]->next->time = 2;
        station[i]->accident = 0;
        station[i]->next->accident = 0;

    }


    
    for(int i=0;i<ekisuu;i++){
        printf("%s\n", eki[i]);
        printf("%d\n", station[i]->next->nextstation);
    }
}