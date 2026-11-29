#include <stdio.h>

#define MAX 20
#define MAX_BLOK 200

/* 0 = BOS anlaminda, 1..n = surec numarasini ifade eder */
int gantt_no[MAX_BLOK];
int gantt_bas[MAX_BLOK];
int gantt_bit[MAX_BLOK];
int gantt_say = 0;
int ctx_say = 0;

/* SJF ALGORITMA KISMINI YAZAN OGRENCI: ELIF SU CINARCI */

/* Yazan: Elif Su Cinarci
 * Gantt ve baglam degisimi sayaclarini sifirlar.
 */
void sifirla(void) {
    gantt_say = 0;
    ctx_say = 0;
}

/* Yazan: Elif Su Cinarci
 * Gantt'a bir blok ekler; no = 0 ise bosta blogu ekler.
 */
void gantt_ekle(int no, int bas, int bit) {
    if (gantt_say >= MAX_BLOK) {
        return;
    }
    gantt_no[gantt_say] = no;
    gantt_bas[gantt_say] = bas;
    gantt_bit[gantt_say] = bit;
    gantt_say++;
}

/* Yazan: Elif Su Cinarci
 * Kesintisiz SJF algoritmasini calistirir, Gantt'i doldurur ve bitis zamanlarini hesaplar.
 */
void sjf(int n, int gelis[], int cpu[], int bitis[]) {
    int t = 0, biten = 0, onceki = 0;
    int i, sec, en_erken;

    sifirla();
    for (i = 0; i < n; i++) {
        bitis[i] = -1;
    }

    while (biten < n) {
        sec = -1;
        for (i = 0; i < n; i++) {
            if (bitis[i] == -1 && gelis[i] <= t) {
                if (sec == -1) {
                    sec = i;
                } else if (cpu[i] < cpu[sec]) {
                    sec = i;
                } else if (cpu[i] == cpu[sec] && gelis[i] < gelis[sec]) {
                    sec = i;
                } else if (cpu[i] == cpu[sec] && gelis[i] == gelis[sec] && i < sec) {
                    sec = i;
                }
            }
        }

        if (sec == -1) {
            en_erken = -1;
            for (i = 0; i < n; i++) {
                if (bitis[i] == -1 && (en_erken == -1 || gelis[i] < en_erken)) {
                    en_erken = gelis[i];
                }
            }
            gantt_ekle(0, t, en_erken);
            t = en_erken;
        } else {
            if (onceki != 0 && onceki != sec + 1) {
                ctx_say++;
            }
            onceki = sec + 1;
            gantt_ekle(sec + 1, t, t + cpu[sec]);
            t = t + cpu[sec];
            bitis[sec] = t;
            biten++;
        }
    }
}

/* Yazan: Elif Su Cinarci
 * Donus ve bekleme surelerini hesaplar.
 */
void hesapla(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[]) {
    int i;
    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }
}

/* Yazan: Elif Su Cinarci
 * Ortalama bekleme ve ortalama donus suresini pointer parametrelerle dondurur.
 */
void ortalamalar(int n, int bekleme[], int donus[], double *ort_bek, double *ort_don) {
    int i, tb = 0, td = 0;
    for (i = 0; i < n; i++) {
        tb = tb + bekleme[i];
        td = td + donus[i];
    }
    *ort_bek = (double)tb / n;
    *ort_don = (double)td / n;
}

/* Yazan: Elif Su Cinarci
 * Gantt semasini satirda en fazla 6 blok olacak sekilde yazdirir.
 */
void gantt_yazdir(void) {
    int i;
    for (i = 0; i < gantt_say; i++) {
        if (gantt_no[i] == 0) {
            printf("[BOS %d-%d] ", gantt_bas[i], gantt_bit[i]);
        } else {
            printf("[P%d %d-%d] ", gantt_no[i], gantt_bas[i], gantt_bit[i]);
        }
        if ((i + 1) % 6 == 0 || i == gantt_say - 1) {
            printf("\n");
        }
    }
}

/* Yazan: Elif Su Cinarci
 * Sonuc tablosunu surec numarasi sirasiyla yazdirir.
 */
void tablo_yazdir(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[]) {
    int i;
    printf("No\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }
}

/* FCFS ALGORITMA KISMINI YAZAN OGRENCI: Eslem Elif Kartal */

/* Yazan: Elif Eslem Kartal
 * Kullanicidan surec sayisini, gelis/CPU surelerini ve quantum degerini alir.
 */
void veri_oku(int *n, int gelis[], int cpu[], int *quantum) {
    int i;
    printf("Surec sayisini girin: ");
    scanf("%d", n);

    for (i = 0; i < *n; i++) {
        printf("P%d gelis zamani ve CPU suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }

    printf("Round Robin quantum suresi: ");
    scanf("%d", quantum);
}

/* Yazan: Elif Eslem Kartal
 * Yeni algoritma baslamadan once eski sonuclari ve sayaci sifirlar.
 */
void sistemi_sifirla(int n, int bitis[], int donus[], int bekleme[], int *baglam) {
    int i;
    for (i = 0; i < n; i++) {
        bitis[i] = 0;
        donus[i] = 0;
        bekleme[i] = 0;
    }
    *baglam = 0;
}

/* Yazan: Elif Eslem Kartal
 * FCFS Gantt semasini satir basina en fazla 6 blok olacak sekilde ekrana yazar.
 */
void fcfs_gantt_yazdir(int p_no, int bas, int bit, int sifirla) {
    static int blok_sayisi = 0;

    if (sifirla == 1) {
        if (blok_sayisi > 0) {
            printf("\n");
        }
        blok_sayisi = 0;
        return;
    }

    if (p_no == -1) {
        printf("[BOS %d-%d] ", bas, bit);
    } else {
        printf("[P%d %d-%d] ", p_no, bas, bit);
    }

    blok_sayisi++;
    if (blok_sayisi == 6) {
        printf("\n");
        blok_sayisi = 0;
    }
}

/* Yazan: Elif Eslem Kartal
 * FCFS algoritmasina gore surecleri siralar ve zaman cizelgesiyle sureleri hesaplar.
 */
void fcfs_calistir(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[], int *baglam) {
    int sira[MAX];
    int i, j, temp;

    for (i = 0; i < n; i++) {
        sira[i] = i;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            int a = sira[j];
            int b = sira[j + 1];

            if (gelis[a] > gelis[b] || (gelis[a] == gelis[b] && a > b)) {
                temp = sira[j];
                sira[j] = sira[j + 1];
                sira[j + 1] = temp;
            }
        }
    }

    int saat = 0;
    int onceki = -1;
    *baglam = 0;

    printf("\n--- FCFS Gantt Semasi ---\n");

    for (i = 0; i < n; i++) {
        int idx = sira[i];

        if (saat < gelis[idx]) {
            fcfs_gantt_yazdir(-1, saat, gelis[idx], 0);
            saat = gelis[idx];
        }

        if (onceki != -1 && onceki != idx) {
            (*baglam)++;
        }

        int baslangic = saat;
        saat += cpu[idx];

        fcfs_gantt_yazdir(idx + 1, baslangic, saat, 0);

        bitis[idx] = saat;
        donus[idx] = bitis[idx] - gelis[idx];
        bekleme[idx] = donus[idx] - cpu[idx];

        onceki = idx;
    }

    fcfs_gantt_yazdir(0, 0, 0, 1);
}

/* ROUND ROBIN ALGORITMASINI YAZAN OGRENCI: Deniz Kivrak */

#define RR_MAX_SUREC 20    /* en fazla surec sayisi */
#define RR_MAX_BLOK  200   /* Gantt'a eklenebilecek en fazla blok */
#define RR_BOS       0     /* Gantt'ta bosta blogunu gosteren surec numarasi */

int rrGanttSurec[RR_MAX_BLOK];   /* blogun surec numarasi (BOS = 0) */
int rrGanttBas[RR_MAX_BLOK];     /* blogun baslangic zamani */
int rrGanttBit[RR_MAX_BLOK];     /* blogun bitis zamani */
int rrGanttSayisi;               /* simdiye kadar eklenen blok sayisi */
int rrBaglamSayisi;              /* baglam degisimi sayaci */
int rrSonSurec;                  /* Gantt'taki son SUREC blogunun numarasi (0 = henuz yok) */

/* Yazan: Deniz Kivrak
 * Her algoritmadan once cagrilir. Gantt blok sayisini,
 * baglam degisimi sayacini ve "son surec" bilgisini sifirlar; boylece
 * bir onceki algoritmanin kalintilari yeni algoritmayi etkilemez.
 */
void rrSistemiSifirla(void)
{
    int i;
    for (i = 0; i < RR_MAX_BLOK; i++) {
        rrGanttSurec[i] = 0;
        rrGanttBas[i] = 0;
        rrGanttBit[i] = 0;
    }
    rrGanttSayisi = 0;
    rrBaglamSayisi = 0;
    rrSonSurec = 0;
}

/* Yazan: Deniz Kivrak
 * Gantt semasina bir blok ekler (surecNo = 0 ise bosta blogu).
 * Eklenen blok bir surec blogu ise ve kendinden onceki son surec
 * blogundan farkli bir surece aitse baglam degisimi sayacini 1 arttirir.
 * Ilk surec blogu ve bosta bloklari sayaca dahil edilmez; ayni surec
 * art arda calisirsa sayac artmaz.
 */
void rrGantaEkle(int surecNo, int bas, int bit)
{
    if (rrGanttSayisi >= RR_MAX_BLOK) {
        return;   /* dizi tasmasin diye koruma */
    }

    rrGanttSurec[rrGanttSayisi] = surecNo;
    rrGanttBas[rrGanttSayisi] = bas;
    rrGanttBit[rrGanttSayisi] = bit;
    rrGanttSayisi++;

    if (surecNo != RR_BOS) {
        if (rrSonSurec != 0 && rrSonSurec != surecNo) {
            rrBaglamSayisi++;
        }
        rrSonSurec = surecNo;
    }
}

/* Yazan: Deniz Kivrak
 * Gantt semasini ekrana yazar. Surec bloklari [P1 0-5],
 * bosta bloklari [BOS 18-20] bicimindedir. Her satirda en fazla 6 blok
 * bulunur.
 */
void rrGanttYazdir(void)
{
    int i;

    printf("Gantt Semasi:\n");
    for (i = 0; i < rrGanttSayisi; i++) {
        if (rrGanttSurec[i] == RR_BOS) {
            printf("[BOS %d-%d] ", rrGanttBas[i], rrGanttBit[i]);
        } else {
            printf("[P%d %d-%d] ", rrGanttSurec[i], rrGanttBas[i], rrGanttBit[i]);
        }

        if ((i + 1) % 6 == 0 || i == rrGanttSayisi - 1) {
            printf("\n");
        }
    }
}

/* Yazan: Deniz Kivrak
 * Bitmemis sureclerin (kalan > 0) en erken gelis zamanini
 * bulup dondurur. CPU bosta kaldiginda saati nereye ilerletecegimizi
 * belirlemek icin kullanilir. Diziler adresle gectigi icin burada
 * sadece okunur, degistirilmez.
 */
int rrEnErkenGelis(int n, int gelis[], int kalan[])
{
    int i;
    int enErken = -1;

    for (i = 0; i < n; i++) {
        if (kalan[i] > 0) {
            if (enErken == -1 || gelis[i] < enErken) {
                enErken = gelis[i];
            }
        }
    }
    return enErken;
}

/* Yazan: Deniz Kivrak
 * Round Robin zamanlamasini simule eder.
 * Sureclar P1..Pn sirasiyla dairesel dolasilir. Sirasi gelen surec
 * gelmisse (gelis <= saat) ve bitmemisse en fazla "zamanDilimi" kadar
 * calisir, aksi halde atlanir. Bir turda hicbir surec calismadiysa CPU
 * bostadir: saat, bitmemis sureclerin en erken gelisine ilerletilir,
 * Gantt'a bosta blogu eklenir ve yeni tur P1'den baslar.
 */
void roundRobin(int n, int gelis[], int cpu[], int bitis[], int zamanDilimi)
{
    int kalan[RR_MAX_SUREC];
    int saat = 0;
    int bitenSayisi = 0;
    int i;
    int turdaCalisan;
    int calismaSuresi;
    int hedef;

    rrSistemiSifirla();

    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
        bitis[i] = 0;
    }

    while (bitenSayisi < n) {
        turdaCalisan = 0;

        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                if (kalan[i] < zamanDilimi) {
                    calismaSuresi = kalan[i];
                } else {
                    calismaSuresi = zamanDilimi;
                }

                rrGantaEkle(i + 1, saat, saat + calismaSuresi);
                saat += calismaSuresi;
                kalan[i] -= calismaSuresi;
                turdaCalisan = 1;

                if (kalan[i] == 0) {
                    bitis[i] = saat;
                    bitenSayisi++;
                }
            }
        }

        if (turdaCalisan == 0 && bitenSayisi < n) {
            hedef = rrEnErkenGelis(n, gelis, kalan);
            rrGantaEkle(RR_BOS, saat, hedef);
            saat = hedef;
        }
    }
}

/* Yazan: Deniz Kivrak
 * Ortalama bekleme ve ortalama donus suresini hesaplar.
 * Donus = bitis - gelis, Bekleme = donus - cpu.
 * Iki sonuc dondurmek gerektigi icin return yetmez; bu yuzden sonuclar
 * pointer parametrelerle (ortBekleme, ortDonus) cagiranin degiskenlerine yazilir.
 */
void rrOrtalamalar(int n, int gelis[], int cpu[], int bitis[],
                   double *ortBekleme, double *ortDonus)
{
    int i;
    int donus;
    int toplamBekleme = 0;
    int toplamDonus = 0;

    for (i = 0; i < n; i++) {
        donus = bitis[i] - gelis[i];
        toplamDonus += donus;
        toplamBekleme += donus - cpu[i];
    }

    *ortBekleme = (double)toplamBekleme / n;
    *ortDonus = (double)toplamDonus / n;
}

/* Yazan: Deniz Kivrak
 * Sonuc tablosunu surec numarasi sirasiyla yazar: numara,
 * gelis, CPU suresi, bitis, donus ve bekleme. Paralel dizilerde ayni
 * indeks ayni surece ait oldugu icin veri tutarlidir.
 */
void rrSonucTablosuYazdir(int n, int gelis[], int cpu[], int bitis[])
{
    int i;
    int donus;

    printf("\nSonuc Tablosu:\n");
    printf("Surec  Gelis  CPU  Bitis  Donus  Bekleme\n");
    for (i = 0; i < n; i++) {
        donus = bitis[i] - gelis[i];
        printf("P%-5d %-6d %-4d %-6d %-6d %-6d\n",
               i + 1, gelis[i], cpu[i], bitis[i], donus, donus - cpu[i]);
    }
}

/* Yazan: Deniz Kivrak
 * Ozeti yazar: ortalama bekleme, ortalama donus (virgulden
 * sonra 2 basamak) ve baglam degisimi sayisi. Ortalamalari hesaplamak
 * icin rrOrtalamalar() fonksiyonunu cagirir.
 */
void rrOzetYazdir(int n, int gelis[], int cpu[], int bitis[])
{
    double ortBekleme;
    double ortDonus;

    rrOrtalamalar(n, gelis, cpu, bitis, &ortBekleme, &ortDonus);

    printf("\nOzet:\n");
    printf("Ortalama bekleme suresi : %.2f\n", ortBekleme);
    printf("Ortalama donus suresi   : %.2f\n", ortDonus);
    printf("Baglam degisimi sayisi  : %d\n", rrBaglamSayisi);
}

/* ORTAK ANA PROGRAM: Elif Su Cinarci, Eslem Elif Kartal, Deniz Kivrak */

/*
 * Surecleri tek seferde okuyup FCFS, SJF ve Round Robin
 * algoritmalarini sirayla calistirir ve ortalama bekleme surelerini karsilastirir.
 */
int main(void) {
    int n, quantum;
    int gelis[MAX], cpu[MAX];
    int bitis[MAX], donus[MAX], bekleme[MAX];
    double ort_bek, ort_don;
    double ort_bek_fcfs, ort_bek_sjf, ort_bek_rr;
    int baglam_degisimi = 0;

    veri_oku(&n, gelis, cpu, &quantum);

    /* 1. FCFS */
    sistemi_sifirla(n, bitis, donus, bekleme, &baglam_degisimi);
    fcfs_calistir(n, gelis, cpu, bitis, donus, bekleme, &baglam_degisimi);
    ortalamalar(n, bekleme, donus, &ort_bek, &ort_don);
    ort_bek_fcfs = ort_bek;
    tablo_yazdir(n, gelis, cpu, bitis, donus, bekleme);
    printf("Ort. bekleme: %.2f  Ort. donus: %.2f  Baglam degisimi: %d\n",
           ort_bek, ort_don, baglam_degisimi);

    /* 2. SJF */
    sistemi_sifirla(n, bitis, donus, bekleme, &baglam_degisimi);
    sjf(n, gelis, cpu, bitis);
    hesapla(n, gelis, cpu, bitis, donus, bekleme);
    ortalamalar(n, bekleme, donus, &ort_bek, &ort_don);
    ort_bek_sjf = ort_bek;
    printf("\n--- SJF Gantt Semasi ---\n");
    gantt_yazdir();
    tablo_yazdir(n, gelis, cpu, bitis, donus, bekleme);
    printf("Ort. bekleme: %.2f  Ort. donus: %.2f  Baglam degisimi: %d\n",
           ort_bek, ort_don, ctx_say);

    /* 3. Round Robin */
    printf("\n--- Round Robin ---\n");
    roundRobin(n, gelis, cpu, bitis, quantum);
    rrGanttYazdir();
    rrSonucTablosuYazdir(n, gelis, cpu, bitis);
    rrOzetYazdir(n, gelis, cpu, bitis);
    rrOrtalamalar(n, gelis, cpu, bitis, &ort_bek_rr, &ort_don);

    /* Karsilastirma (esitlikte FCFS -> SJF -> Round Robin) */
    printf("\n=== KARSILASTIRMA (Ortalama Bekleme Suresi) ===\n");
    printf("FCFS: %.2f | SJF: %.2f | Round Robin: %.2f\n",
           ort_bek_fcfs, ort_bek_sjf, ort_bek_rr);

    if (ort_bek_fcfs <= ort_bek_sjf && ort_bek_fcfs <= ort_bek_rr) {
        printf("En dusuk ortalama bekleme suresi: FCFS (%.2f)\n", ort_bek_fcfs);
    } else if (ort_bek_sjf <= ort_bek_fcfs && ort_bek_sjf <= ort_bek_rr) {
        printf("En dusuk ortalama bekleme suresi: SJF (%.2f)\n", ort_bek_sjf);
    } else {
        printf("En dusuk ortalama bekleme suresi: Round Robin (%.2f)\n", ort_bek_rr);
    }

    return 0;
}
