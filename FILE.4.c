/* ROUND ROBIN ALGORITMASINI YAZAN OGRENCI: Deniz Kivrak */

#include <stdio.h>

#define RR_MAX_SUREC 20    /* en fazla surec sayisi */
#define RR_MAX_BLOK  200   /* Gantt'a eklenebilecek en fazla blok */
#define RR_BOS       0     /* Gantt'ta bosta blogunu gosteren surec numarasi */

int rrGanttSurec[RR_MAX_BLOK];   /* blogun surec numarasi (BOS = 0) */
int rrGanttBas[RR_MAX_BLOK];     /* blogun baslangic zamani */
int rrGanttBit[RR_MAX_BLOK];     /* blogun bitis zamani */
int rrGanttSayisi;               /* simdiye kadar eklenen blok sayisi */
int rrBaglamSayisi;              /* baglam degisimi sayaci */
int rrSonSurec;                  /* Gantt'taki son SUREC blogunun numarasi (0 = henuz yok) */


/* Yazan: Deniz
- Her algoritmadan once cagrilir. Gantt blok sayisini,
- baglam degisimi sayacini ve "son surec" bilgisini sifirlar; boylece
- bir onceki algoritmanin kalintilari yeni algoritmayi etkilemez.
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


/* Yazan: Deniz
- Gantt semasina bir blok ekler (surecNo = 0 ise bosta blogu).
- Eklenen blok bir surec blogu ise ve kendinden onceki son surec
- blogundan farkli bir surece aitse baglam degisimi sayacini 1 arttirir.
- Ilk surec blogu ve bosta bloklari sayaca dahil edilmez; ayni surec
- art arda calisirsa sayac artmaz.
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


/* Yazan: Deniz
- Gantt semasini ekrana yazar. Surec bloklari [P1 0-5],
- bosta bloklari [BOS 18-20] bicimindedir. Her satirda en fazla 6 blok
- bulunur.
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

        /* 6 blokta bir satir sonu; son blokta da satir bitsin */
        if ((i + 1) % 6 == 0 || i == rrGanttSayisi - 1) {
            printf("\n");
        }
    }
}


/* Yazan: Deniz
- Bitmemis sureclerin (kalan > 0) en erken gelis zamanini
- bulup dondurur. CPU bosta kaldiginda saati nereye ilerletecegimizi
- belirlemek icin kullanilir. Diziler adresle gectigi icin burada
- sadece okunur, degistirilmez.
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


/* Yazan: Deniz
- Round Robin zamanlamasini simule eder.
- Sureclar P1..Pn sirasiyla dairesel dolasilir. Sirasi gelen surec
- gelmisse (gelis <= saat) ve bitmemisse en fazla "zamanDilimi" kadar
- calisir, aksi halde atlanir. Bir turda hicbir surec calismadiysa CPU
- bostadir: saat, bitmemis sureclerin en erken gelisine ilerletilir,
- Gantt'a bosta blogu eklenir ve yeni tur P1'den baslar.
 */
void roundRobin(int n, int gelis[], int cpu[], int bitis[], int zamanDilimi)
{
    int kalan[RR_MAX_SUREC];   /* lokal: her surecin kalan CPU suresi */
    int saat = 0;              /* simulasyon saati */
    int bitenSayisi = 0;
    int i;
    int turdaCalisan;          /* bu turda en az bir surec calisti mi? */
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
                /* en fazla zamanDilimi kadar, kalan sureden fazla degil */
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

        /* Hicbir surec calismadiysa CPU bosta: saati ilerlet */
        if (turdaCalisan == 0 && bitenSayisi < n) {
            hedef = rrEnErkenGelis(n, gelis, kalan);
            rrGantaEkle(RR_BOS, saat, hedef);
            saat = hedef;
        }
    }
}


/* Yazan: Deniz
- Ortalama bekleme ve ortalama donus suresini hesaplar.
- Donus = bitis - gelis, Bekleme = donus - cpu.
- Iki sonuc dondurmek gerektigi icin return yetmez (return tek deger
- dondurur); bu yuzden sonuclar pointer parametrelerle (ortBekleme,
- ortDonus) cagiranin degiskenlerine yazilir.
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


/* Yazan: Deniz
- Sonuc tablosunu surec numarasi sirasiyla yazar: numara,
- gelis, CPU suresi, bitis, donus ve bekleme. Paralel dizilerde ayni
- indeks ayni surece ait oldugu icin veri tutarlidir.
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


/* Yazan: Deniz
- Ozeti yazar: ortalama bekleme, ortalama donus (virgulden
- sonra 2 basamak) ve baglam degisimi sayisi. Ortalamalari hesaplamak
- icin rrOrtalamalar() fonksiyonunu cagirir.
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


/* Yazan: Deniz
- Giris tamponunda kalan karakterleri (hatali girilen
- harfler, fazla sayilar vb.) satir sonuna kadar siler; boylece
- gecersiz bir giris sonraki scanf cagrisini bozmaz.
 */
void rrTamponuTemizle(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* karakterleri at */
    }
}


/* Yazan: Deniz
- Mesaji yazip bir tamsayi okur. Giris sayi degilse veya
- [alt, ust] araligi disindaysa uyari verir ve gecerli deger girilene
- kadar tekrar sorar. Giris tamamen biterse (EOF) -1 dondurur
- (gecerli degerler her zaman 1 veya daha buyuktur, karismaz).
 */
int rrTamsayiOku(const char *mesaj, int alt, int ust)
{
    int deger;
    int sonuc;

    while (1) {
        printf("%s", mesaj);
        sonuc = scanf("%d", &deger);

        if (sonuc == EOF) {
            printf("\nGiris sonlandi, program kapatiliyor.\n");
            return -1;
        }
        if (sonuc != 1) {
            printf("UYARI: Gecersiz komut! Lutfen bir tamsayi girin.\n");
            rrTamponuTemizle();
            continue;
        }
        rrTamponuTemizle();

        if (deger < alt || deger > ust) {
            printf("UYARI: Gecersiz deger! %d ile %d arasinda bir sayi girin.\n",
                   alt, ust);
            continue;
        }
        return deger;
    }
}


/* Yazan: Deniz
- Round Robin bolumunu bagimsiz test etmek icin yardimci
- calistirici fonksiyon. Ortak ana akisa baglanirken roundRobin()
- cagrilariyla birlikte kullanilabilir.
 */
void rrBolumunuCalistir(void)
{
    int gelis[RR_MAX_SUREC];
    int cpu[RR_MAX_SUREC];
    int bitis[RR_MAX_SUREC];
    int n;
    int zamanDilimi;
    int i;
    int sonuc;

    n = rrTamsayiOku("Surec sayisi: ", 1, RR_MAX_SUREC);
    if (n == -1) {
        return;
    }
    zamanDilimi = rrTamsayiOku("Zaman dilimi (quantum): ", 1, 1000000);
    if (zamanDilimi == -1) {
        return;
    }

    for (i = 0; i < n; i++) {
        while (1) {
            printf("P%d gelis ve CPU suresi: ", i + 1);
            sonuc = scanf("%d %d", &gelis[i], &cpu[i]);

            if (sonuc == EOF) {
                printf("\nGiris sonlandi, program kapatiliyor.\n");
                return;
            }
            if (sonuc != 2) {
                printf("UYARI: Gecersiz komut! Iki tamsayi girin (ornek: 0 5).\n");
                rrTamponuTemizle();
                continue;
            }
            rrTamponuTemizle();

            if (gelis[i] < 0) {
                printf("UYARI: Gelis zamani negatif olamaz.\n");
                continue;
            }
            if (cpu[i] < 1) {
                printf("UYARI: CPU suresi en az 1 olmalidir.\n");
                continue;
            }
            break;
        }
    }

    printf("\n=== ROUND ROBIN ===\n");
    roundRobin(n, gelis, cpu, bitis, zamanDilimi);
    rrGanttYazdir();
    rrSonucTablosuYazdir(n, gelis, cpu, bitis);
    rrOzetYazdir(n, gelis, cpu, bitis);
}

int main(void)
{
    rrBolumunuCalistir();
    return 0;
}
