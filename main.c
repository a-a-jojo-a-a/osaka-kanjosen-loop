/*
 * 大阪環状線トラブル時の代替経路探索システム
 *
 * 駅・バス停を「頂点」、電車・徒歩・バスでの移動を「辺」としたグラフを
 * 2次元配列（隣接行列）で持ち、ダイクストラ法で最短経路を求める。
 * 事故・運休が起きた区間の電車の辺を使えなくしてから、もう一度探索する。
 *
 * 本システムは経路再探索の検証を目的としており、
 * 実際の運行情報や時刻表とは異なります。
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define ekisuu 19      /* 環状線の駅の数 */
#define ex 50          /* 頂点の最大数（バス停を足すための空きを含む） */
#define MUGEN 100000   /* まだたどり着けていない */

/* 辺の種類 */
#define NASHI 0
#define DENSHA 1
#define TOHO 2
#define BUS 3

/* 頂点の名前（入力用のローマ字） */
char *eki[ex] = {"Osaka", "Temma", "Sakuranomiya",
    "Kyobashi","Osakajokoen","Morinomiya","Tamatsukuri",
    "Tsuruhashi","Momodani","Teradacho","Tennoji",
    "Shin-Imamiya","Imamiya","Ashiharabashi","Taisho",
    "Bentencho","Nishi-Kujo","Noda","Fukushima",
    "Teradacho-ekimae","Abenobashi"
};

/* 頂点の名前（表示用） */
char *ekimei[ex] = {"大阪駅","天満駅","桜ノ宮駅",
    "京橋駅","大阪城公園駅","森ノ宮駅","玉造駅",
    "鶴橋駅","桃谷駅","寺田町駅","天王寺駅",
    "新今宮駅","今宮駅","芦原橋駅","大正駅",
    "弁天町駅","西九条駅","野田駅","福島駅",
    "寺田町駅前バス停","あべの橋バス停"
};

int n = 0;               /* 今使っている頂点の数 */
int jikan[ex][ex];       /* jikan[a][b] = aからbへの移動時間（分）。0ならつながっていない */
int shurui[ex][ex];      /* 辺の種類（電車・徒歩・バス） */
int matsu[ex][ex];       /* 乗る前の待ち時間（分）。バスだけに使う */
int jiko[ex][ex];        /* 1なら事故・運休で通れない */

/* aとbを両方向につなぐ */
void tsunagu(int a,int b,int t,int kind,int wait){
    jikan[a][b]=t;
    jikan[b][a]=t;
    shurui[a][b]=kind;
    shurui[b][a]=kind;
    matsu[a][b]=wait;
    matsu[b][a]=wait;
}

/* 交通データを登録する */
void junbi(void){
    /* 環状線：隣どうしの駅を電車で2分 */
    for(int i=0;i<ekisuu;i++){
        int j=i+1;
        if(i==ekisuu-1){
            j=0;
        }
        tsunagu(i,j,2,DENSHA,0);
    }

    /* バス：大阪シティバス13系統 寺田町駅前 ～ あべの橋
     * 所要時間7分（平日14:33発の時刻表より）。
     * 昼間はおよそ40分に1本なので、待ち時間は平均の20分とする。
     * 駅とバス停のあいだの徒歩時間は概算。 */
    n=21;
    tsunagu(9,19,2,TOHO,0);     /* 寺田町駅 ～ 寺田町駅前バス停 */
    tsunagu(19,20,7,BUS,20);    /* 寺田町駅前 ～ あべの橋 */
    tsunagu(20,10,3,TOHO,0);    /* あべの橋バス停 ～ 天王寺駅 */
}

/* 比べやすいように、小文字にしてハイフンと空白を消す */
void seiki(const char *moto,char *saki){
    int k=0;
    for(int i=0;moto[i]!='\0';i++){
        if(moto[i]=='-' || moto[i]==' '){
            continue;
        }
        saki[k]=tolower((unsigned char)moto[i]);
        k++;
    }
    saki[k]='\0';
}

/* 1行読み込んで、最後の改行を消す。読めなければ0を返す */
int gyou(char *buf,int size){
    if(fgets(buf,size,stdin)==NULL){
        return 0;
    }
    buf[strcspn(buf,"\r\n")]='\0';
    return 1;
}

/* 駅を番号かローマ字で入力してもらい、番号を返す（環状線の駅だけ） */
int eki_nyuryoku(const char *midashi){
    char buf[100],a[100],b[100];
    while(1){
        printf("%s（番号かローマ字）：",midashi);
        if(gyou(buf,sizeof(buf))==0){
            return -1;
        }
        int kazu=1;
        if(buf[0]=='\0'){
            kazu=0;
        }
        for(int i=0;buf[i]!='\0';i++){
            if(!isdigit((unsigned char)buf[i])){
                kazu=0;
            }
        }
        if(kazu){
            int x;
            sscanf(buf,"%d",&x);
            if(x>=0 && x<ekisuu){
                return x;
            }
        }else{
            seiki(buf,a);
            for(int i=0;i<ekisuu;i++){
                seiki(eki[i],b);
                if(a[0]!='\0' && strcmp(a,b)==0){
                    return i;
                }
            }
        }
        printf("  その駅は見つかりません。0～%dの番号か、駅名のローマ字で入力してください。\n",ekisuu-1);
    }
}

/* 時刻を「14:00」の形で入力してもらい、0時からの分で返す */
int jikoku_nyuryoku(void){
    char buf[100];
    while(1){
        printf("出発時刻（例 14:00）：");
        if(gyou(buf,sizeof(buf))==0){
            return -1;
        }
        int h,m;
        char nokori;
        if(sscanf(buf,"%d:%d%c",&h,&m,&nokori)==2 && h>=0 && h<24 && m>=0 && m<60){
            return h*60+m;
        }
        printf("  時刻は「14:00」のように 0:00～23:59 で入力してください。\n");
    }
}

/* 数字を1つ入力してもらう（low～highの範囲） */
int bango_nyuryoku(const char *midashi,int low,int high){
    char buf[100];
    while(1){
        printf("%s",midashi);
        if(gyou(buf,sizeof(buf))==0){
            return -1;
        }
        int x;
        char nokori;
        if(sscanf(buf,"%d%c",&x,&nokori)==1 && x>=low && x<=high){
            return x;
        }
        printf("  %d～%dの数字で入力してください。\n",low,high);
    }
}

/* 環状線のa～bの区間を、両方向とも通れなくする */
void kukan_tomeru(int a,int b){
    jiko[a][b]=1;
    jiko[b][a]=1;
}

/*
 * ダイクストラ法
 * startからendまでの最短時間を返す。行けなければ-1を返す。
 * pre[]には「どの頂点から来たか」が入る（経路の復元に使う）。
 */
int timesystem2(int start,int end,int pre[]){
    int total[ex], done[ex];
    for(int i=0;i<n;i++){
        done[i]=0;
        total[i]=MUGEN;
        pre[i]=-1;
    }
    total[start]=0;

    while(1){
        /* ① 未確定の中で、合計時間が一番小さい頂点uを探す */
        int u=-1;
        for(int i=0;i<n;i++){
            if(done[i]==0 && total[i]<MUGEN){
                if(u==-1 || total[i]<total[u]){
                    u=i;
                }
            }
        }
        /* ② もう行ける頂点がない */
        if(u==-1){
            return -1;
        }
        /* ③ uを確定する。④ 到着駅なら終わり */
        done[u]=1;
        if(u==end){
            break;
        }
        /* ⑤ uから行ける頂点の時間を、短くなるなら書き換える */
        for(int v=0;v<n;v++){
            if(jikan[u][v]>0 && jiko[u][v]==0 && done[v]==0){
                int t=total[u]+matsu[u][v]+jikan[u][v];
                if(t<total[v]){
                    total[v]=t;
                    pre[v]=u;
                }
            }
        }
    }
    return total[end];
}

/* 0時からの分を「14:05」の形で表示する */
void jikoku_hyoji(int fun){
    int yokujitsu=0;
    while(fun>=24*60){
        fun-=24*60;
        yokujitsu++;
    }
    printf("%d:%02d",fun/60,fun%60);
    if(yokujitsu>0){
        printf("（翌日）");
    }
}

/* 経路を表示する。電車が続く区間は1つにまとめる */
void keiro_hyoji(int start,int end,int pre[],int total,int shuppatsu){
    int keiro[ex];
    int kazu=0;
    for(int i=end;i!=-1;i=pre[i]){
        keiro[kazu]=i;
        kazu++;
    }
    /* keiro[kazu-1]が出発、keiro[0]が到着なので、後ろから表示する */
    printf("%s\n",ekimei[start]);
    int i=kazu-1;
    while(i>0){
        int a=keiro[i];
        int b=keiro[i-1];
        int kind=shurui[a][b];
        if(kind==DENSHA){
            int fun=0;
            int kukan=0;
            int hoko=b;
            while(i>0 && shurui[keiro[i]][keiro[i-1]]==DENSHA){
                fun+=jikan[keiro[i]][keiro[i-1]];
                kukan++;
                i--;
            }
            printf("↓ 電車 %d分（%s方面・%d駅）\n",fun,ekimei[hoko],kukan);
        }else if(kind==TOHO){
            printf("↓ 徒歩 %d分\n",jikan[a][b]);
            i--;
        }else{
            printf("↓ バス %d分（待ち時間 %d分を含むと %d分）\n",jikan[a][b],matsu[a][b],matsu[a][b]+jikan[a][b]);
            i--;
        }
        printf("%s\n",ekimei[keiro[i]]);
    }
    printf("合計所要時間：%d分\n",total);
    printf("到着予定時刻：");
    jikoku_hyoji(shuppatsu+total);
    printf("\n");
}

/* 探索して結果を表示する */
void kensaku(int start,int end,int shuppatsu){
    int pre[ex];
    int total=timesystem2(start,end,pre);
    if(total==-1){
        printf("現在登録されている交通データでは\n代替経路が見つかりませんでした。\n");
        return;
    }
    keiro_hyoji(start,end,pre,total,shuppatsu);
}

void eki_ichiran(void){
    printf("---- 大阪環状線の駅 ----\n");
    for(int i=0;i<ekisuu;i++){
        printf("%2d: %-14s",i,eki[i]);
        if(i%3==2 || i==ekisuu-1){
            printf("\n");
        }
    }
    printf("------------------------\n");
}

int main(void){
    junbi();
    eki_ichiran();

    int start=eki_nyuryoku("出発駅");
    if(start==-1) return 0;
    int end=eki_nyuryoku("到着駅");
    if(end==-1) return 0;
    int shuppatsu=jikoku_nyuryoku();
    if(shuppatsu==-1) return 0;

    printf("\n事故・運休 0:なし 1:あり\n");
    int aru=bango_nyuryoku("選択：",0,1);
    if(aru==-1) return 0;

    int jikoeki=-1;
    if(aru==1){
        jikoeki=eki_nyuryoku("事故が起きた駅");
        if(jikoeki==-1) return 0;
        int mae=jikoeki-1;
        if(jikoeki==0){
            mae=ekisuu-1;
        }
        int ato=jikoeki+1;
        if(jikoeki==ekisuu-1){
            ato=0;
        }
        printf("どの区間ですか？\n");
        printf("  1: %s ～ %s\n",eki[mae],eki[jikoeki]);
        printf("  2: %s ～ %s\n",eki[jikoeki],eki[ato]);
        printf("  3: 両方（%sの電車が使えない）\n",eki[jikoeki]);
        int sentaku=bango_nyuryoku("選択：",1,3);
        if(sentaku==-1) return 0;
        if(sentaku==1 || sentaku==3){
            kukan_tomeru(mae,jikoeki);
        }
        if(sentaku==2 || sentaku==3){
            kukan_tomeru(jikoeki,ato);
        }
    }

    printf("\n==== 経路 ====\n");
    if(start==end){
        printf("出発駅と到着駅が同じです。\n");
        return 0;
    }
    if(aru==1){
        /* 比較用に、事故がないときの経路も出す */
        int pre[ex];
        int heijou;
        int hozon[ex][ex];
        memcpy(hozon,jiko,sizeof(jiko));
        memset(jiko,0,sizeof(jiko));
        heijou=timesystem2(start,end,pre);
        memcpy(jiko,hozon,sizeof(jiko));
        printf("（通常時は %d分）\n\n",heijou);
        printf("【事故を避けた経路】\n");
    }
    kensaku(start,end,shuppatsu);
    return 0;
}
