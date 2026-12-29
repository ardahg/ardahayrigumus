#include <stdio.h>
#include <string.h>

#define N 12

struct personel {
    char ad[50];
    char soyad[50];
    double satis;
};

/* Dosyayi oku ve satislari performans degerlerine donustur. */
int ekleDegistir(struct personel *dizi)
{
    FILE *dosya = fopen("satis.txt", "r");
    double enb;
    int i;

    if (dosya == NULL) {
        printf("satis.txt acilamadi.\n");
        return 0;
    }

    for (i = 0; i < N; i++) {
        if (fscanf(dosya, "%49s %49s %lf",
                   (dizi+i)->soyad, (dizi+i)->ad,
                   &(dizi+i)->satis) != 3) {
            printf("Dosyada 12 gecerli kayit olmali.\n");
            fclose(dosya);
            return 0;
        }
    }
    fclose(dosya);

    /* En buyuk satis degerini bul. */
    enb = dizi->satis;
    for (i = 1; i < N; i++)
        if ((dizi+i)->satis > enb)
            enb = (dizi+i)->satis;

    /* SPD = ENB - SD */
    for (i = 0; i < N; i++)
        (dizi+i)->satis = enb - (dizi+i)->satis;

    printf("En buyuk satis: %.2f\n", enb);
    return 1;
}

/* Ada gore sirala, sonucu dosyaya ve ekrana yazdir. */
int siralayarakYazdir(struct personel *dizi)
{
    struct personel gecici;
    FILE *dosya;
    int i, j;

    /* Kabarcik siralama: yan yana iki adi karsilastir. */
    for (i = 0; i < N-1; i++) {
        for (j = 0; j < N-1-i; j++) {
            if (strcmp((dizi+j)->ad, (dizi+j+1)->ad) > 0) {
                gecici = *(dizi+j);
                *(dizi+j) = *(dizi+j+1);
                *(dizi+j+1) = gecici;
            }
        }
    }

    dosya = fopen("prfrmns.txt", "w");
    if (dosya == NULL) {
        printf("prfrmns.txt acilamadi.\n");
        return 0;
    }

    for (i = 0; i < N; i++) {
        if (fprintf(dosya, "%s %s %.2f\n",
                    (dizi+i)->ad, (dizi+i)->soyad,
                    (dizi+i)->satis) < 0) {
            fclose(dosya);
            return 0;
        }
        printf("%s %s %.2f\n", (dizi+i)->ad,
               (dizi+i)->soyad, (dizi+i)->satis);
    }

    if (fclose(dosya) != 0)
        return 0;
    return 1;
}

int main(void)
{
    struct personel calisanlar[N];

    if (!ekleDegistir(calisanlar))
        return 1;
    if (!siralayarakYazdir(calisanlar))
        return 1;

    printf("12 kayit prfrmns.txt dosyasina yazildi.\n");
    return 0;
}
