#include <stdio.h>
#define ekisuu 19
int main(void){
    char *eki[ekisuu] = {"Osaka", "Temma", "Sakuranomiya",
        "Kyobashi","Osakajokoen","Morinomiya","Tamatsukuri",
        "Tsuruhashi","Momodani","Teradacho","Tennoji",
        "Shin-Imamiya","Imamiya","Ashiharabashi","Taisho",
        "Bentencho","Nishi-Kujo","Noda","Fukushima"
    };

    for(int i=0;i<ekisuu;i++){
        printf("%s\n", eki[i]);
    }
}