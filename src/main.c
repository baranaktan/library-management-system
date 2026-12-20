#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h> 

// Structure Tanýmlamalarý
typedef struct Yazar {
    int yazarID;
    char ad[50];
    char soyad[50];
    struct Yazar* next;
} Yazar;

typedef struct Ogrenci {
    char ad[50];
    char soyad[50];
    int puan;
    char ogrenciNo[9];
    struct Ogrenci* next;
    struct Ogrenci* prev;
} Ogrenci;

typedef struct KitapOrnegi {
    char etiketNo[20];
    char durum[20]; // "RAFTA" ya da student ID
    struct KitapOrnegi* next;
} KitapOrnegi;

typedef struct Kitap {
    char ad[100];
    char ISBN[14];
    int adet;
    KitapOrnegi* ornekler;
    struct Kitap* next;
} Kitap;

typedef struct KitapYazar {
    char ISBN[14];
    int yazarID;
} KitapYazar;

typedef struct IslemGecmisi {
    char ogrenciNo[9];
    char etiketNo[20];
    int islemTuru; // 0: ödünç al, 1: teslim et
    char tarih[11]; // YYYY-MM-DD format
} IslemGecmisi;

typedef struct KutuphaneData {
    Yazar* yazarListesi;
    Ogrenci* ogrenciListesi;
    Kitap* kitapListesi;
    KitapYazar* kitapYazarDizisi;
    IslemGecmisi* islemGecmisiDizisi;
    int kitapYazarSayisi;
    int islemGecmisiSayisi;
} KutuphaneData;

// Function prototipleri
void menu(KutuphaneData* data);
void yazarEkle(KutuphaneData* data);
void yazarSil(KutuphaneData* data);
void yazarGuncelle(KutuphaneData* data);
void yazarListele(KutuphaneData* data);
void yazarBilgiGoruntule(KutuphaneData* data);
void ogrenciEkle(KutuphaneData* data);
void ogrenciSil(KutuphaneData* data);
void ogrenciGuncelle(KutuphaneData* data);
void ogrenciListele(KutuphaneData* data);
void ogrenciBilgiGoruntule(KutuphaneData* data);
void kitapTeslimEtmemisOgrencileriListele(KutuphaneData* data);
void cezaliOgrencileriListele(KutuphaneData* data);
void kitapEkle(KutuphaneData* data);
void kitapSil(KutuphaneData* data);
void kitapGuncelle(KutuphaneData* data);
void kitapListele(KutuphaneData* data);
void kitapOduncAl(KutuphaneData* data);
void kitapTeslimEt(KutuphaneData* data);
void kitapBilgiGoruntule(KutuphaneData* data);
void raftakiKitaplariListele(KutuphaneData* data);
void zamanindaTeslimEdilmeyenKitaplariListele(KutuphaneData* data);
void kitabinYazariniGuncelle(KutuphaneData* data);
void kitapYazarEkle(KutuphaneData* data);
void kitapYazarSil(KutuphaneData* data);
void dosyalardanVerileriYukle(KutuphaneData* data);
void dosyalaragVeriKaydet(KutuphaneData* data);
char* guncelTarihAl();
int tarihFarkiHesapla(char* tarih1, char* tarih2);
void dataInitialize(KutuphaneData* data);
void dataCleanup(KutuphaneData* data);
int yazarVarMi(KutuphaneData* data, int yazarID);
int kitapVarMi(KutuphaneData* data, char* ISBN);
int ogrenciVarMi(KutuphaneData* data, char* ogrenciNo);
int sonrakiYazarID(KutuphaneData* data);

// Yardýmcý Fonksiyonlar
char* guncelTarihAl() {
    static char tarih[11];
    time_t t = time(NULL);
    struct tm* tm = localtime(&t);
    sprintf(tarih, "%04d-%02d-%02d", tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday);
    return tarih;
}

int tarihFarkiHesapla(char* tarih1, char* tarih2) {
    struct tm tm1 = {0}, tm2 = {0};
    time_t t1, t2;
    
    sscanf(tarih1, "%d-%d-%d", &tm1.tm_year, &tm1.tm_mon, &tm1.tm_mday);
    sscanf(tarih2, "%d-%d-%d", &tm2.tm_year, &tm2.tm_mon, &tm2.tm_mday);
    
    tm1.tm_year -= 1900;
    tm1.tm_mon -= 1;
    tm2.tm_year -= 1900;
    tm2.tm_mon -= 1;
    
    t1 = mktime(&tm1);
    t2 = mktime(&tm2);
    
    return (int)((t2 - t1) / (24 * 60 * 60));
}

void dataInitialize(KutuphaneData* data) {
    data->yazarListesi = NULL;
    data->ogrenciListesi = NULL;
    data->kitapListesi = NULL;
    data->kitapYazarDizisi = NULL;
    data->islemGecmisiDizisi = NULL;
    data->kitapYazarSayisi = 0;
    data->islemGecmisiSayisi = 0;
}

void dataCleanup(KutuphaneData* data) {
    // Yazarlarý temizle
    while (data->yazarListesi) {
        Yazar* temp = data->yazarListesi;
        data->yazarListesi = data->yazarListesi->next;
        free(temp);
    }
    
    // Öðrencileri temizle
    while (data->ogrenciListesi) {
        Ogrenci* temp = data->ogrenciListesi;
        data->ogrenciListesi = data->ogrenciListesi->next;
        free(temp);
    }
    
    // Kitaplarý ve kopyalarýný temizle
    while (data->kitapListesi) {
        Kitap* tempBook = data->kitapListesi;
        data->kitapListesi = data->kitapListesi->next;
        
        while (tempBook->ornekler) {
            KitapOrnegi* tempCopy = tempBook->ornekler;
            tempBook->ornekler = tempBook->ornekler->next;
            free(tempCopy);
        }
        free(tempBook);
    }
    
    // Dizileri temizle
    if (data->kitapYazarDizisi) free(data->kitapYazarDizisi);
    if (data->islemGecmisiDizisi) free(data->islemGecmisiDizisi);
}

// Doðrulama Fonksiyonlarý
int yazarVarMi(KutuphaneData* data, int yazarID) {
    Yazar* temp = data->yazarListesi;
    while (temp) {
        if (temp->yazarID == yazarID) return 1;
        temp = temp->next;
    }
    return 0;
}

int kitapVarMi(KutuphaneData* data, char* ISBN) {
    Kitap* temp = data->kitapListesi;
    while (temp) {
        if (strcmp(temp->ISBN, ISBN) == 0) return 1;
        temp = temp->next;
    }
    return 0;
}

int ogrenciVarMi(KutuphaneData* data, char* ogrenciNo) {
    Ogrenci* temp = data->ogrenciListesi;
    while (temp) {
        if (strcmp(temp->ogrenciNo, ogrenciNo) == 0) return 1;
        temp = temp->next;
    }
    return 0;
}

int sonrakiYazarID(KutuphaneData* data) {
    int maxID = 0;
    Yazar* temp = data->yazarListesi;
    while (temp) {
        if (temp->yazarID > maxID) maxID = temp->yazarID;
        temp = temp->next;
    }
    return maxID + 1;
}

// YAZAR ÝÞLEMLERÝ
void yazarEkle(KutuphaneData* data) {
    Yazar* yeni = (Yazar*)malloc(sizeof(Yazar));
    
    yeni->yazarID = sonrakiYazarID(data);
    printf("Yazar adýný girin: ");
    scanf("%s", yeni->ad);
    printf("Yazar soyadýný girin: ");
    scanf("%s", yeni->soyad);
    yeni->next = NULL;
    
    // Sýralý ekleme (yazarID'ye göre)
    if (!data->yazarListesi || data->yazarListesi->yazarID > yeni->yazarID) {
        yeni->next = data->yazarListesi;
        data->yazarListesi = yeni;
    } else {
        Yazar* temp = data->yazarListesi;
        while (temp->next && temp->next->yazarID < yeni->yazarID) {
            temp = temp->next;
        }
        yeni->next = temp->next;
        temp->next = yeni;
    }
    
    dosyalaragVeriKaydet(data);
    printf("Yazar baþarýyla eklendi. (ID: %d)\n", yeni->yazarID);
}

void yazarSil(KutuphaneData* data) {
    int yazarID;
    printf("Silinecek yazar ID'sini girin: ");
    scanf("%d", &yazarID);
    
    // Yazarýn kitabý var mý kontrolü
    int i;
    for (i = 0; i < data->kitapYazarSayisi; i++) {
        if (data->kitapYazarDizisi[i].yazarID == yazarID) {
            printf("Bu yazara ait kitaplar var! Önce kitap-yazar iliþkilerini silin.\n");
            return;
        }
    }
    
    Yazar* temp = data->yazarListesi;
    Yazar* prev = NULL;
    
    while (temp && temp->yazarID != yazarID) {
        prev = temp;
        temp = temp->next;
    }
    
    if (!temp) {
        printf("Yazar bulunamadý!\n");
        return;
    }
    
    if (prev) {
        prev->next = temp->next;
    } else {
        data->yazarListesi = temp->next;
    }
    
    free(temp);
    dosyalaragVeriKaydet(data);
    printf("Yazar baþarýyla silindi.\n");
}

void yazarGuncelle(KutuphaneData* data) {
    int yazarID;
    printf("Güncellenecek yazar ID'sini girin: ");
    scanf("%d", &yazarID);
    
    Yazar* temp = data->yazarListesi;
    while (temp && temp->yazarID != yazarID) {
        temp = temp->next;
    }
    
    if (!temp) {
        printf("Yazar bulunamadý!\n");
        return;
    }
    
    printf("Mevcut bilgiler - Ad: %s, Soyad: %s\n", temp->ad, temp->soyad);
    printf("Yeni adý girin: ");
    scanf("%s", temp->ad);
    printf("Yeni soyadý girin: ");
    scanf("%s", temp->soyad);
    
    dosyalaragVeriKaydet(data);
    printf("Yazar bilgileri baþarýyla güncellendi.\n");
}

void yazarListele(KutuphaneData* data) {
    printf("\n=== YAZAR LÝSTESÝ ===\n");
    Yazar* temp = data->yazarListesi;
    
    if (!temp) {
        printf("Kayýtlý yazar bulunmuyor.\n");
        return;
    }
    
    while (temp) {
        printf("ID: %d, Ad: %s, Soyad: %s\n", temp->yazarID, temp->ad, temp->soyad);
        temp = temp->next;
    }
}
void yazarBilgiGoruntule(KutuphaneData* data) {
    char yazarAdi[50];
    printf("Yazar adýný girin: ");
    scanf("%s", yazarAdi);
    
    printf("\n=== YAZAR BÝLGÝLERÝ ===\n");
    int bulunanSayisi = 0;
    
    Yazar* yazar = data->yazarListesi;
    while (yazar) {
        if (strcmp(yazar->ad, yazarAdi) == 0) {
            bulunanSayisi++;
            printf("Yazar ID: %d\n", yazar->yazarID);
            printf("Ad: %s\n", yazar->ad);
            printf("Soyad: %s\n", yazar->soyad);
            
            // Bu yazara ait kitaplarý göster
            printf("Kitaplarý:\n");
            int kitapVar = 0;
            int i;
            for (i = 0; i < data->kitapYazarSayisi; i++) {
                if (data->kitapYazarDizisi[i].yazarID == yazar->yazarID) {
                    Kitap* kitap = data->kitapListesi;
                    while (kitap) {
                        if (strcmp(kitap->ISBN, data->kitapYazarDizisi[i].ISBN) == 0) {
                            printf("  - %s (ISBN: %s)\n", kitap->ad, kitap->ISBN);
                            kitapVar = 1;
                            break;
                        }
                        kitap = kitap->next;
                    }
                }
            }
            if (!kitapVar) {
                printf("  Bu yazara ait kitap bulunmuyor.\n");
            }
            printf("-------------------\n");
        }
        yazar = yazar->next;
    }
    
    if (bulunanSayisi == 0) {
        printf("Bu isimde yazar bulunamadý!\n");
    }
}

// ÖÐRENCÝ ÝÞLEMLERÝ
void ogrenciEkle(KutuphaneData* data) {
    Ogrenci* yeni = (Ogrenci*)malloc(sizeof(Ogrenci));
    
    printf("Öðrenci adýný girin: ");
    scanf("%s", yeni->ad);
    printf("Öðrenci soyadýný girin: ");
    scanf("%s", yeni->soyad);
    printf("8 haneli öðrenci numarasýný girin: ");
    scanf("%s", yeni->ogrenciNo);
    
    // Öðrenci var mý kontolü
    if (ogrenciVarMi(data, yeni->ogrenciNo)) {
        printf("Bu öðrenci numarasý zaten kayýtlý!\n");
        free(yeni);
        return;
    }
    
    yeni->puan = 100; // Baþlangýç puaný
    yeni->next = NULL;
    yeni->prev = NULL;
    
    // Çift yönlü linked list'e ekleme
    if (!data->ogrenciListesi) {
        data->ogrenciListesi = yeni;
    } else {
        Ogrenci* temp = data->ogrenciListesi;
        while (temp->next) temp = temp->next;
        temp->next = yeni;
        yeni->prev = temp;
    }
    
    dosyalaragVeriKaydet(data);
    printf("Öðrenci baþarýyla eklendi.\n");
}

void ogrenciSil(KutuphaneData* data) {
    char ogrenciNo[9];
    printf("Silinecek öðrenci numarasýný girin: ");
    scanf("%s", ogrenciNo);
    
    Ogrenci* temp = data->ogrenciListesi;
    while (temp && strcmp(temp->ogrenciNo, ogrenciNo) != 0) {
        temp = temp->next;
    }
    
    if (!temp) {
        printf("Öðrenci bulunamadý!\n");
        return;
    }
    
    // Odünç alýnan kitaplar kontrolü
    int borrowed_count = 0;
    Kitap* kitap = data->kitapListesi;
    while (kitap) {
        KitapOrnegi* ornek = kitap->ornekler;
        while (ornek) {
            if (strcmp(ornek->durum, ogrenciNo) == 0) {
                borrowed_count++;
                printf("Ödünç kitap: %s (Etiket: %s)\n", kitap->ad, ornek->etiketNo);
            }
            ornek = ornek->next;
        }
        kitap = kitap->next;
    }
    
    if (borrowed_count > 0) {
        printf("Öðrencinin %d adet teslim etmediði kitap var! Önce kitaplarý teslim alýn.\n", borrowed_count);
        return;
    }
    
    // Çift baðlantýlý listeden kaldýr
    if (temp->prev) {
        temp->prev->next = temp->next;
    } else {
        data->ogrenciListesi = temp->next;
    }
    
    if (temp->next) {
        temp->next->prev = temp->prev;
    }
    
    free(temp);
    dosyalaragVeriKaydet(data);
    printf("Öðrenci baþarýyla silindi.\n");
}

void ogrenciGuncelle(KutuphaneData* data) {
    char ogrenciNo[9];
    printf("Güncellenecek öðrenci numarasýný girin: ");
    scanf("%s", ogrenciNo);
    
    Ogrenci* temp = data->ogrenciListesi;
    while (temp && strcmp(temp->ogrenciNo, ogrenciNo) != 0) {
        temp = temp->next;
    }
    
    if (!temp) {
        printf("Öðrenci bulunamadý!\n");
        return;
    }
    
    printf("Mevcut bilgiler - Ad: %s, Soyad: %s, Puan: %d\n", temp->ad, temp->soyad, temp->puan);
    printf("Yeni adý girin: ");
    scanf("%s", temp->ad);
    printf("Yeni soyadý girin: ");
    scanf("%s", temp->soyad);
    printf("Yeni puaný girin: ");
    scanf("%d", &temp->puan);
    
    dosyalaragVeriKaydet(data);
    printf("Öðrenci bilgileri baþarýyla güncellendi.\n");
}

void ogrenciListele(KutuphaneData* data) {
    printf("\n=== ÖÐRENCÝ LÝSTESÝ ===\n");
    Ogrenci* temp = data->ogrenciListesi;
    
    if (!temp) {
        printf("Kayýtlý öðrenci bulunmuyor.\n");
        return;
    }
    
    while (temp) {
        printf("No: %s, Ad: %s, Soyad: %s, Puan: %d\n", 
               temp->ogrenciNo, temp->ad, temp->soyad, temp->puan);
        temp = temp->next;
    }
}
void ogrenciBilgiGoruntule(KutuphaneData* data) {
    char aranacak[50];
    int aramaTuru;
    
    printf("Arama türünü seçin:\n");
    printf("1. Öðrenci No ile ara\n");
    printf("2. Ad-Soyad ile ara\n");
    printf("Seçiminiz: ");
    scanf("%d", &aramaTuru);
    
    Ogrenci* bulunanOgrenci = NULL;
    
    if (aramaTuru == 1) {
        printf("Öðrenci numarasýný girin: ");
        scanf("%s", aranacak);
        
        Ogrenci* temp = data->ogrenciListesi;
        while (temp) {
            if (strcmp(temp->ogrenciNo, aranacak) == 0) {
                bulunanOgrenci = temp;
                break;
            }
            temp = temp->next;
        }
    } else if (aramaTuru == 2) {
        char ad[50], soyad[50];
        printf("Adý girin: ");
        scanf("%s", ad);
        printf("Soyadý girin: ");
        scanf("%s", soyad);
        
        Ogrenci* temp = data->ogrenciListesi;
        while (temp) {
            if (strcmp(temp->ad, ad) == 0 && strcmp(temp->soyad, soyad) == 0) {
                bulunanOgrenci = temp;
                break;
            }
            temp = temp->next;
        }
    }
    
    if (!bulunanOgrenci) {
        printf("Öðrenci bulunamadý!\n");
        return;
    }
    
    // Öðrenci bilgilerini göster
    printf("\n=== ÖÐRENCÝ BÝLGÝLERÝ ===\n");
    printf("Ad: %s\n", bulunanOgrenci->ad);
    printf("Soyad: %s\n", bulunanOgrenci->soyad);
    printf("Öðrenci No: %s\n", bulunanOgrenci->ogrenciNo);
    printf("Puan: %d\n", bulunanOgrenci->puan);
    
    // Kitap hareketlerini göster
    printf("\n=== KÝTAP HAREKETLERÝ ===\n");
    int hareketVar = 0;
    int i;
    for (i = 0; i < data->islemGecmisiSayisi; i++) {
        if (strcmp(data->islemGecmisiDizisi[i].ogrenciNo, bulunanOgrenci->ogrenciNo) == 0) {
            hareketVar = 1;
            printf("Tarih: %s, Etiket: %s, Ýþlem: %s\n", 
                   data->islemGecmisiDizisi[i].tarih,
                   data->islemGecmisiDizisi[i].etiketNo,
                   data->islemGecmisiDizisi[i].islemTuru == 0 ? "Ödünç Aldý" : "Teslim Etti");
        }
    }
    
    if (!hareketVar) {
        printf("Hiç kitap hareketi bulunmuyor.\n");
    }
    
    // Þu anda ödünç aldýðý kitaplar
    printf("\n=== ÖDÜNÇ ALINAN KÝTAPLAR ===\n");
    int oduncVar = 0;
    Kitap* kitap = data->kitapListesi;
    while (kitap) {
        KitapOrnegi* ornek = kitap->ornekler;
        while (ornek) {
            if (strcmp(ornek->durum, bulunanOgrenci->ogrenciNo) == 0) {
                oduncVar = 1;
                printf("Kitap: %s (Etiket: %s)\n", kitap->ad, ornek->etiketNo);
            }
            ornek = ornek->next;
        }
        kitap = kitap->next;
    }
    
    if (!oduncVar) {
        printf("Þu anda ödünç alýnmýþ kitap bulunmuyor.\n");
    }
}
void kitapTeslimEtmemisOgrencileriListele(KutuphaneData* data) {
    printf("\n=== KÝTAP TESLÝM ETMEMÝÞ ÖÐRENCÝLER ===\n");
    
    int bulunanSayisi = 0;
    Ogrenci* ogrenci = data->ogrenciListesi;
    
    while (ogrenci) {
        int teslimEtmemisKitapVar = 0;
        
        // Bu öðrencinin ödünç aldýðý kitaplarý kontrol et
        Kitap* kitap = data->kitapListesi;
        while (kitap) {
            KitapOrnegi* ornek = kitap->ornekler;
            while (ornek) {
                if (strcmp(ornek->durum, ogrenci->ogrenciNo) == 0) {
                    if (!teslimEtmemisKitapVar) {
                        printf("Öðrenci: %s %s (No: %s)\n", ogrenci->ad, ogrenci->soyad, ogrenci->ogrenciNo);
                        teslimEtmemisKitapVar = 1;
                        bulunanSayisi++;
                    }
                    printf("  - %s (Etiket: %s)\n", kitap->ad, ornek->etiketNo);
                }
                ornek = ornek->next;
            }
            kitap = kitap->next;
        }
        
        ogrenci = ogrenci->next;
    }
    
    if (bulunanSayisi == 0) {
        printf("Teslim etmemiþ kitabý olan öðrenci bulunmuyor.\n");
    } else {
        printf("Toplam %d öðrencinin teslim etmediði kitap var.\n", bulunanSayisi);
    }
}
void cezaliOgrencileriListele(KutuphaneData* data) {
    printf("\n=== CEZALI ÖÐRENCÝLER ===\n");
    
    int cezaliSayisi = 0;
    Ogrenci* temp = data->ogrenciListesi;
    
    while (temp) {
        if (temp->puan < 100) {
            cezaliSayisi++;
            printf("Ad: %s, Soyad: %s, No: %s, Puan: %d\n", 
                   temp->ad, temp->soyad, temp->ogrenciNo, temp->puan);
        }
        temp = temp->next;
    }
    
    if (cezaliSayisi == 0) {
        printf("Cezalý öðrenci bulunmuyor.\n");
    } else {
        printf("Toplam %d cezalý öðrenci var.\n", cezaliSayisi);
    }
}

// KÝTAP ÝÞLEMLERÝ
void kitapEkle(KutuphaneData* data) {
    Kitap* yeni = (Kitap*)malloc(sizeof(Kitap));
    
    printf("Kitap adýný girin: ");
    getchar(); // Buffer temizleme
    fgets(yeni->ad, sizeof(yeni->ad), stdin);
    yeni->ad[strcspn(yeni->ad, "\n")] = 0; // Newline karakterini sil
    
    printf("13 haneli ISBN numarasýný girin: ");
    scanf("%s", yeni->ISBN);
    
    if (kitapVarMi(data, yeni->ISBN)) {
        printf("Bu ISBN numarasý zaten kayýtlý!\n");
        free(yeni);
        return;
    }
    
    printf("Adet sayýsýný girin: ");
    scanf("%d", &yeni->adet);
    
    yeni->ornekler = NULL;
    yeni->next = NULL;
    
    // Kitap örneklerini oluþtur
    int i;
    for (i = 1; i <= yeni->adet; i++) {
        KitapOrnegi* ornek = (KitapOrnegi*)malloc(sizeof(KitapOrnegi));
        sprintf(ornek->etiketNo, "%s_%d", yeni->ISBN, i);
        strcpy(ornek->durum, "RAFTA");
        ornek->next = yeni->ornekler;
        yeni->ornekler = ornek;
    }
    
    // Sýralý ekleme (önce isim, sonra ISBN)
    if (!data->kitapListesi || 
        strcmp(data->kitapListesi->ad, yeni->ad) > 0 ||
        (strcmp(data->kitapListesi->ad, yeni->ad) == 0 && strcmp(data->kitapListesi->ISBN, yeni->ISBN) > 0)) {
        yeni->next = data->kitapListesi;
        data->kitapListesi = yeni;
    } else {
        Kitap* temp = data->kitapListesi;
        while (temp->next && 
               (strcmp(temp->next->ad, yeni->ad) < 0 ||
                (strcmp(temp->next->ad, yeni->ad) == 0 && strcmp(temp->next->ISBN, yeni->ISBN) < 0))) {
            temp = temp->next;
        }
        yeni->next = temp->next;
        temp->next = yeni;
    }
    
    dosyalaragVeriKaydet(data);
    printf("Kitap baþarýyla eklendi.\n");
}

void kitapSil(KutuphaneData* data) {
    char ISBN[14];
    printf("Silinecek kitabýn ISBN numarasýný girin: ");
    scanf("%s", ISBN);
    
    // Ödünç alýnmýþ mý kontrolü
    Kitap* kitap = data->kitapListesi;
    while (kitap && strcmp(kitap->ISBN, ISBN) != 0) {
        kitap = kitap->next;
    }
    
    if (!kitap) {
        printf("Kitap bulunamadý!\n");
        return;
    }
    
    KitapOrnegi* ornek = kitap->ornekler;
    while (ornek) {
        if (strcmp(ornek->durum, "RAFTA") != 0) {
            printf("Kitabýn ödünç alýnmýþ örnekleri var! Önce teslim alýn.\n");
            return;
        }
        ornek = ornek->next;
    }
    
    // Listeden kaldýr
    Kitap* temp = data->kitapListesi;
    Kitap* prev = NULL;
    
    while (temp && strcmp(temp->ISBN, ISBN) != 0) {
        prev = temp;
        temp = temp->next;
    }
    
    if (prev) {
        prev->next = temp->next;
    } else {
        data->kitapListesi = temp->next;
    }
    
    // Kitap kopyalarýný serbest býrak
    while (temp->ornekler) {
        KitapOrnegi* tempCopy = temp->ornekler;
        temp->ornekler = temp->ornekler->next;
        free(tempCopy);
    }
    
    free(temp);
    dosyalaragVeriKaydet(data);
    printf("Kitap baþarýyla silindi.\n");
}

void kitapGuncelle(KutuphaneData* data) {
    char ISBN[14];
    printf("Güncellenecek kitabýn ISBN numarasýný girin: ");
    scanf("%s", ISBN);
    
    Kitap* temp = data->kitapListesi;
    while (temp && strcmp(temp->ISBN, ISBN) != 0) {
        temp = temp->next;
    }
    
    if (!temp) {
        printf("Kitap bulunamadý!\n");
        return;
    }
    
    printf("Mevcut bilgiler - Ad: %s, Adet: %d\n", temp->ad, temp->adet);
    printf("Yeni kitap adýný girin: ");
    getchar();
    fgets(temp->ad, sizeof(temp->ad), stdin);
    temp->ad[strcspn(temp->ad, "\n")] = 0;
    
    dosyalaragVeriKaydet(data);
    printf("Kitap bilgileri baþarýyla güncellendi.\n");
}

void kitapListele(KutuphaneData* data) {
    printf("\n=== KÝTAP LÝSTESÝ ===\n");
    Kitap* temp = data->kitapListesi;
    
    if (!temp) {
        printf("Kayýtlý kitap bulunmuyor.\n");
        return;
    }
    
    while (temp) {
        printf("Ad: %s, ISBN: %s, Adet: %d\n", temp->ad, temp->ISBN, temp->adet);
        
        // Kitap kopyalarý durumunu göster
        KitapOrnegi* ornek = temp->ornekler;
        while (ornek) {
            printf("  Etiket: %s, Durum: %s\n", ornek->etiketNo, ornek->durum);
            ornek = ornek->next;
        }
        printf("\n");
        temp = temp->next;
    }
}

void kitapOduncAl(KutuphaneData* data) {
    char ogrenciNo[9], ISBN[14];
    
    printf("Öðrenci numarasýný girin: ");
    scanf("%s", ogrenciNo);
    printf("Kitap ISBN'ini girin: ");
    scanf("%s", ISBN);
    
    if (!ogrenciVarMi(data, ogrenciNo)) {
        printf("Öðrenci bulunamadý!\n");
        return;
    }
    
    // Boþta kopya var mý 
    Kitap* kitap = data->kitapListesi;
    while (kitap && strcmp(kitap->ISBN, ISBN) != 0) {
        kitap = kitap->next;
    }
    
    if (!kitap) {
        printf("Kitap bulunamadý!\n");
        return;
    }
    
    KitapOrnegi* ornek = kitap->ornekler;
    while (ornek && strcmp(ornek->durum, "RAFTA") != 0) {
        ornek = ornek->next;
    }
    
    if (!ornek) {
        printf("Kitabýn müsait kopyasý yok!\n");
        return;
    }
    
    // Ödünç al
    strcpy(ornek->durum, ogrenciNo);
    
    // Ýþlem kaydý ekle
    data->islemGecmisiDizisi = (IslemGecmisi*)realloc(data->islemGecmisiDizisi,(data->islemGecmisiSayisi + 1) * sizeof(IslemGecmisi));
                                                     
    strcpy(data->islemGecmisiDizisi[data->islemGecmisiSayisi].ogrenciNo, ogrenciNo);
    strcpy(data->islemGecmisiDizisi[data->islemGecmisiSayisi].etiketNo, ornek->etiketNo);
    data->islemGecmisiDizisi[data->islemGecmisiSayisi].islemTuru = 0;
    strcpy(data->islemGecmisiDizisi[data->islemGecmisiSayisi].tarih, guncelTarihAl());
    data->islemGecmisiSayisi++;
    
    dosyalaragVeriKaydet(data);
    printf("Kitap baþarýyla ödünç verildi. (Etiket: %s)\n", ornek->etiketNo);
}

void kitapTeslimEt(KutuphaneData* data) {
    char etiketNo[20];
    printf("Kitap etiket numarasýný girin: ");
    scanf("%s", etiketNo);
    
    // Kitap kopyasýný bul
    Kitap* kitap = data->kitapListesi;
    KitapOrnegi* ornek = NULL;
    
    while (kitap) {
        KitapOrnegi* temp = kitap->ornekler;
        while (temp) {
            if (strcmp(temp->etiketNo, etiketNo) == 0) {
                ornek = temp;
                break;
            }
            temp = temp->next;
        }
        if (ornek) break;
        kitap = kitap->next;
    }
    
    if (!ornek || strcmp(ornek->durum, "RAFTA") == 0) {
        printf("Etiket bulunamadý veya kitap zaten rafta!\n");
        return;
    }
    
    // Ödünç tarihini bul
    char* oduncTarihi = NULL;
    int i;
    for (i = data->islemGecmisiSayisi - 1; i >= 0; i--) {
        if (strcmp(data->islemGecmisiDizisi[i].etiketNo, etiketNo) == 0 && 
            data->islemGecmisiDizisi[i].islemTuru == 0) {
            oduncTarihi = data->islemGecmisiDizisi[i].tarih;
            break;
        }
    }
    
    char ogrenciNo[9];
    strcpy(ogrenciNo, ornek->durum);
    strcpy(ornek->durum, "RAFTA");
    
    // Geç iade mi(>15 gün)
    if (oduncTarihi) {
        char* bugunTarihi = guncelTarihAl();
        int gunFarki = tarihFarkiHesapla(oduncTarihi, bugunTarihi);
        
        if (gunFarki > 15) {
            Ogrenci* ogrenci = data->ogrenciListesi;
            while (ogrenci && strcmp(ogrenci->ogrenciNo, ogrenciNo) != 0) {
                ogrenci = ogrenci->next;
            }
            if (ogrenci) {
                ogrenci->puan -= 10;
                printf("Geç teslim (%d gün) nedeniyle 10 puan cezasý uygulandý.\n", gunFarki);
            }
        }
    }
    
    // Ýade iþlemi ekle
    data->islemGecmisiDizisi = (IslemGecmisi*)realloc(data->islemGecmisiDizisi, (data->islemGecmisiSayisi + 1) * sizeof(IslemGecmisi));                                                    
    strcpy(data->islemGecmisiDizisi[data->islemGecmisiSayisi].ogrenciNo, ogrenciNo);
    strcpy(data->islemGecmisiDizisi[data->islemGecmisiSayisi].etiketNo, etiketNo);
    data->islemGecmisiDizisi[data->islemGecmisiSayisi].islemTuru = 1;
    strcpy(data->islemGecmisiDizisi[data->islemGecmisiSayisi].tarih, guncelTarihAl());
    data->islemGecmisiSayisi++;
    
    dosyalaragVeriKaydet(data);
    printf("Kitap baþarýyla teslim alýndý.\n");
}
void kitapBilgiGoruntule(KutuphaneData* data) {
    char kitapAdi[100];
    printf("Kitap adýný girin: ");
    getchar(); // Buffer temizleme
    fgets(kitapAdi, sizeof(kitapAdi), stdin);
    kitapAdi[strcspn(kitapAdi, "\n")] = 0; // Newline karakterini sil
    
    printf("\n=== KÝTAP BÝLGÝLERÝ ===\n");
    int bulunanSayisi = 0;
    
    Kitap* temp = data->kitapListesi;
    while (temp) {
        if (strcmp(temp->ad, kitapAdi) == 0) {
            bulunanSayisi++;
            printf("Kitap Adý: %s\n", temp->ad);
            printf("ISBN: %s\n", temp->ISBN);
            printf("Toplam Adet: %d\n", temp->adet);
            
            // Yazarlarý göster
            printf("Yazarlar: ");
            int yazarVar = 0;
            int i;
            for (i = 0; i < data->kitapYazarSayisi; i++) {
                if (strcmp(data->kitapYazarDizisi[i].ISBN, temp->ISBN) == 0) {
                    Yazar* yazar = data->yazarListesi;
                    while (yazar) {
                        if (yazar->yazarID == data->kitapYazarDizisi[i].yazarID) {
                            if (yazarVar) printf(", ");
                            printf("%s %s", yazar->ad, yazar->soyad);
                            yazarVar = 1;
                            break;
                        }
                        yazar = yazar->next;
                    }
                }
            }
            if (!yazarVar) printf("Yazar bilgisi yok");
            printf("\n");
            
            // Örnek kopyalarý göster
            printf("Örnek Kopyalar:\n");
            KitapOrnegi* ornek = temp->ornekler;
            while (ornek) {
                printf("  Etiket: %s, Durum: %s\n", ornek->etiketNo, ornek->durum);
                ornek = ornek->next;
            }
            printf("-------------------\n");
        }
        temp = temp->next;
    }
    
    if (bulunanSayisi == 0) {
        printf("Bu isimde kitap bulunamadý!\n");
    }
}
void raftakiKitaplariListele(KutuphaneData* data) {
    printf("\n=== RAFTAKI KÝTAPLAR ===\n");
    
    int raftakiSayisi = 0;
    Kitap* kitap = data->kitapListesi;
    
    while (kitap) {
        KitapOrnegi* ornek = kitap->ornekler;
        int raftakiOrnek = 0;
        
        while (ornek) {
            if (strcmp(ornek->durum, "RAFTA") == 0) {
                if (raftakiOrnek == 0) {
                    printf("Kitap: %s (ISBN: %s)\n", kitap->ad, kitap->ISBN);
                    raftakiOrnek = 1;
                    raftakiSayisi++;
                }
                printf("  Etiket: %s\n", ornek->etiketNo);
            }
            ornek = ornek->next;
        }
        
        kitap = kitap->next;
    }
    
    if (raftakiSayisi == 0) {
        printf("Rafta kitap bulunmuyor.\n");
    }
}
void zamanindaTeslimEdilmeyenKitaplariListele(KutuphaneData* data) {
    printf("\n=== ZAMANINDA TESLÝM EDÝLMEYEN KÝTAPLAR ===\n");
    
    char* bugun = guncelTarihAl();
    int gecKitapSayisi = 0;
    
    Kitap* kitap = data->kitapListesi;
    while (kitap) {
        KitapOrnegi* ornek = kitap->ornekler;
        while (ornek) {
            if (strcmp(ornek->durum, "RAFTA") != 0) {
                // Ödünç alýnma tarihini bul
                int i;
                for (i = data->islemGecmisiSayisi - 1; i >= 0; i--) {
                    if (strcmp(data->islemGecmisiDizisi[i].etiketNo, ornek->etiketNo) == 0 && 
                        data->islemGecmisiDizisi[i].islemTuru == 0) {
                        
                        int gunFarki = tarihFarkiHesapla(data->islemGecmisiDizisi[i].tarih, bugun);
                        if (gunFarki > 15) {
                            gecKitapSayisi++;
                            printf("Kitap: %s (Etiket: %s)\n", kitap->ad, ornek->etiketNo);
                            printf("  Öðrenci: %s\n", ornek->durum);
                            printf("  Ödünç Alým Tarihi: %s\n", data->islemGecmisiDizisi[i].tarih);
                            printf("  Gecikme: %d gün\n", gunFarki - 15);
                            printf("-------------------\n");
                        }
                        break;
                    }
                }
            }
            ornek = ornek->next;
        }
        kitap = kitap->next;
    }
    
    if (gecKitapSayisi == 0) {
        printf("Zamanýnda teslim edilmeyen kitap bulunmuyor.\n");
    }
}
void kitabinYazariniGuncelle(KutuphaneData* data) {
    char ISBN[14];
    int eskiYazarID, yeniYazarID;
    
    printf("Kitap ISBN'ini girin: ");
    scanf("%s", ISBN);
    printf("Eski yazar ID'sini girin: ");
    scanf("%d", &eskiYazarID);
    printf("Yeni yazar ID'sini girin: ");
    scanf("%d", &yeniYazarID);
    
    if (!kitapVarMi(data, ISBN)) {
        printf("Bu ISBN'ye sahip kitap bulunamadý!\n");
        return;
    }
    
    if (!yazarVarMi(data, yeniYazarID)) {
        printf("Yeni yazar ID'si bulunamadý!\n");
        return;
    }
    
    // Ýliþkiyi bul ve güncelle
    int bulundu = 0;
    int i;
    for (i = 0; i < data->kitapYazarSayisi; i++) {
        if (strcmp(data->kitapYazarDizisi[i].ISBN, ISBN) == 0 && 
            data->kitapYazarDizisi[i].yazarID == eskiYazarID) {
            data->kitapYazarDizisi[i].yazarID = yeniYazarID;
            bulundu = 1;
            break;
        }
    }
    
    if (bulundu) {
        dosyalaragVeriKaydet(data);
        printf("Kitap-yazar iliþkisi baþarýyla güncellendi.\n");
    } else {
        printf("Bu kitap-yazar iliþkisi bulunamadý!\n");
    }
}

// KÝTAP-YAZAR ÝLÝÞKÝLERÝ
void kitapYazarEkle(KutuphaneData* data) {
    char ISBN[14];
    int yazarID;
    
    printf("Kitap ISBN'ini girin: ");
    scanf("%s", ISBN);
    printf("Yazar ID'sini girin: ");
    scanf("%d", &yazarID);
    
    // Kitabýn ve yazarýn varlýðýný doðrula
    if (!kitapVarMi(data, ISBN)) {
        printf("Bu ISBN'ye sahip kitap bulunamadý!\n");
        return;
    }
    
    if (!yazarVarMi(data, yazarID)) {
        printf("Bu ID'ye sahip yazar bulunamadý!\n");
        return;
    }
    
    // Ýliþkinin mevcut olup olmadýðýný kontrol et
    int i;
    for (i = 0; i < data->kitapYazarSayisi; i++) {
        if (strcmp(data->kitapYazarDizisi[i].ISBN, ISBN) == 0 && 
            data->kitapYazarDizisi[i].yazarID == yazarID) {
            printf("Bu kitap-yazar iliþkisi zaten mevcut!\n");
            return;
        }
    }
    
    // Yeni iliþki ekle
    data->kitapYazarDizisi = (KitapYazar*)realloc(data->kitapYazarDizisi, 
                                                  (data->kitapYazarSayisi + 1) * sizeof(KitapYazar));
    strcpy(data->kitapYazarDizisi[data->kitapYazarSayisi].ISBN, ISBN);
    data->kitapYazarDizisi[data->kitapYazarSayisi].yazarID = yazarID;
    data->kitapYazarSayisi++;
    
    dosyalaragVeriKaydet(data);
    printf("Kitap-yazar iliþkisi baþarýyla eklendi.\n");
}

void kitapYazarSil(KutuphaneData* data) {
    char ISBN[14];
    int yazarID;
    
    printf("Kitap ISBN'ini girin: ");
    scanf("%s", ISBN);
    printf("Yazar ID'sini girin: ");
    scanf("%d", &yazarID);
    
    int found = -1;
    int i;
    for (i = 0; i < data->kitapYazarSayisi; i++) {
        if (strcmp(data->kitapYazarDizisi[i].ISBN, ISBN) == 0 && 
            data->kitapYazarDizisi[i].yazarID == yazarID) {
            found = i;
            break;
        }
    }
    
    if (found == -1) {
        printf("Bu kitap-yazar iliþkisi bulunamadý!\n");
        return;
    }
    
    
    for (i = found; i < data->kitapYazarSayisi - 1; i++) {
        data->kitapYazarDizisi[i] = data->kitapYazarDizisi[i + 1];
    }
    data->kitapYazarSayisi--;
    
    dosyalaragVeriKaydet(data);
    printf("Kitap-yazar iliþkisi baþarýyla silindi.\n");
}

// DOSYA ÝÞLEMLERÝ
void dosyalardanVerileriYukle(KutuphaneData* data) {
    FILE* file;
    char line[256];
    
    // Yazar yükle
    file = fopen("yazarlar.csv", "r");
    if (file) {
        while (fgets(line, sizeof(line), file)) {
            Yazar* yeni = (Yazar*)malloc(sizeof(Yazar));
            sscanf(line, "%d,%[^,],%s", &yeni->yazarID, yeni->ad, yeni->soyad);
            yeni->next = NULL;
            
            if (!data->yazarListesi || data->yazarListesi->yazarID > yeni->yazarID) {
                yeni->next = data->yazarListesi;
                data->yazarListesi = yeni;
            } else {
                Yazar* temp = data->yazarListesi;
                while (temp->next && temp->next->yazarID < yeni->yazarID) {
                    temp = temp->next;
                }
                yeni->next = temp->next;
                temp->next = yeni;
            }
        }
        fclose(file);
    }
    
    // Öðrenci yükle
    file = fopen("ogrenciler.csv", "r");
    if (file) {
        while (fgets(line, sizeof(line), file)) {
            Ogrenci* yeni = (Ogrenci*)malloc(sizeof(Ogrenci));
            sscanf(line, "%[^,],%[^,],%d,%s", yeni->ad, yeni->soyad, &yeni->puan, yeni->ogrenciNo);
            yeni->next = NULL;
            yeni->prev = NULL;
            
            if (!data->ogrenciListesi) {
                data->ogrenciListesi = yeni;
            } else {
                Ogrenci* temp = data->ogrenciListesi;
                while (temp->next) temp = temp->next;
                temp->next = yeni;
                yeni->prev = temp;
            }
        }
        fclose(file);
    }
    
    //Kitap yükle
    file = fopen("kitaplar.csv", "r");
    if (file) {
        while (fgets(line, sizeof(line), file)) {
            Kitap* yeni = (Kitap*)malloc(sizeof(Kitap));
            char* token = strtok(line, ",");
            strcpy(yeni->ad, token);
            token = strtok(NULL, ",");
            strcpy(yeni->ISBN, token);
            token = strtok(NULL, ",");
            yeni->adet = atoi(token);
            
            yeni->ornekler = NULL;
            yeni->next = NULL;
            
            // Kitap kopyalarý oluþtur
            int i;
            for (i = 1; i <= yeni->adet; i++) {
                KitapOrnegi* ornek = (KitapOrnegi*)malloc(sizeof(KitapOrnegi));
                sprintf(ornek->etiketNo, "%s_%d", yeni->ISBN, i);
                strcpy(ornek->durum, "RAFTA");
                ornek->next = yeni->ornekler;
                yeni->ornekler = ornek;
            }
            
            // Sýralý ekleme
            if (!data->kitapListesi || 
                strcmp(data->kitapListesi->ad, yeni->ad) > 0 ||
                (strcmp(data->kitapListesi->ad, yeni->ad) == 0 && strcmp(data->kitapListesi->ISBN, yeni->ISBN) > 0)) {
                yeni->next = data->kitapListesi;
                data->kitapListesi = yeni;
            } else {
                Kitap* temp = data->kitapListesi;
                while (temp->next && 
                       (strcmp(temp->next->ad, yeni->ad) < 0 ||
                        (strcmp(temp->next->ad, yeni->ad) == 0 && strcmp(temp->next->ISBN, yeni->ISBN) < 0))) {
                    temp = temp->next;
                }
                yeni->next = temp->next;
                temp->next = yeni;
            }
        }
        fclose(file);
    }
    
    // Kitap yazar iliþkilerini yükle
    file = fopen("kitapyazar.csv", "r");
    if (file) {
        data->kitapYazarSayisi = 0;
        while (fgets(line, sizeof(line), file)) data->kitapYazarSayisi++;
        rewind(file);
        
        if (data->kitapYazarSayisi > 0) {
            data->kitapYazarDizisi = (KitapYazar*)malloc(data->kitapYazarSayisi * sizeof(KitapYazar));
            int i = 0;
            while (fgets(line, sizeof(line), file) && i < data->kitapYazarSayisi) {
                sscanf(line, "%[^,],%d", data->kitapYazarDizisi[i].ISBN, &data->kitapYazarDizisi[i].yazarID);
                i++;
            }
        }
        fclose(file);
    }
    
    // Ýþlem geçmiþini yükle
    file = fopen("islemgecmisi.csv", "r");
    if (file) {
        data->islemGecmisiSayisi = 0;
        while (fgets(line, sizeof(line), file)) data->islemGecmisiSayisi++;
        rewind(file);
        
        if (data->islemGecmisiSayisi > 0) {
            data->islemGecmisiDizisi = (IslemGecmisi*)malloc(data->islemGecmisiSayisi * sizeof(IslemGecmisi));
            int i = 0;
            while (fgets(line, sizeof(line), file) && i < data->islemGecmisiSayisi) {
                sscanf(line, "%[^,],%[^,],%d,%s", 
                       data->islemGecmisiDizisi[i].ogrenciNo,
                       data->islemGecmisiDizisi[i].etiketNo,
                       &data->islemGecmisiDizisi[i].islemTuru,
                       data->islemGecmisiDizisi[i].tarih);
                
                // Ýþlem geçmiþine göre kitap durumunu güncelle
                if (data->islemGecmisiDizisi[i].islemTuru == 0) {
                    Kitap* kitap = data->kitapListesi;
                    while (kitap) {
                        KitapOrnegi* ornek = kitap->ornekler;
                        while (ornek) {
                            if (strcmp(ornek->etiketNo, data->islemGecmisiDizisi[i].etiketNo) == 0) {
                                strcpy(ornek->durum, data->islemGecmisiDizisi[i].ogrenciNo);
                                break;
                            }
                            ornek = ornek->next;
                        }
                        if (ornek) break;
                        kitap = kitap->next;
                    }
                }
                i++;
            }
        }
        fclose(file);
    }
}

void dosyalaragVeriKaydet(KutuphaneData* data) {
    FILE* file;
    
    // Yazarlarý kaydet
    file = fopen("yazarlar.csv", "w");
    if (file) {
        Yazar* temp = data->yazarListesi;
        while (temp) {
            fprintf(file, "%d,%s,%s\n", temp->yazarID, temp->ad, temp->soyad);
            temp = temp->next;
        }
        fclose(file);
    }
    
    // Öðrencileri kaydet
    file = fopen("ogrenciler.csv", "w");
    if (file) {
        Ogrenci* temp = data->ogrenciListesi;
        while (temp) {
            fprintf(file, "%s,%s,%d,%s\n", temp->ad, temp->soyad, temp->puan, temp->ogrenciNo);
            temp = temp->next;
        }
        fclose(file);
    }
    
    // Kitaplarý kaydet
    file = fopen("kitaplar.csv", "w");
    if (file) {
        Kitap* temp = data->kitapListesi;
        while (temp) {
            fprintf(file, "%s,%s,%d\n", temp->ad, temp->ISBN, temp->adet);
            temp = temp->next;
        }
        fclose(file);
    }
    
    // Yazar kitap iliþkilerini kaydet
    file = fopen("kitapyazar.csv", "w");
    if (file) {
    	int i;
        for (i = 0; i < data->kitapYazarSayisi; i++) {
            fprintf(file, "%s,%d\n", data->kitapYazarDizisi[i].ISBN, data->kitapYazarDizisi[i].yazarID);
        }
        fclose(file);
    }
    
    // Ýþlem geçmiþini kaydet
    file = fopen("islemgecmisi.csv", "w");
    if (file) {
    	int i;
        for (i= 0; i < data->islemGecmisiSayisi; i++) {
            fprintf(file, "%s,%s,%d,%s\n", 
                    data->islemGecmisiDizisi[i].ogrenciNo,
                    data->islemGecmisiDizisi[i].etiketNo,
                    data->islemGecmisiDizisi[i].islemTuru,
                    data->islemGecmisiDizisi[i].tarih);
        }
        fclose(file);
    }
}

// MENU SÝSTEMÝ
void menu(KutuphaneData* data) {
    int secim;
    int devam = 1;
    
    while (devam) {
        printf("\n=== KÜTÜPHANE OTOMASYON SÝSTEMÝ ===\n");
        printf("=== YAZAR ÝÞLEMLERÝ ===\n");
        printf("1. Yazar Ekle\n");
        printf("2. Yazar Sil\n");
        printf("3. Yazar Güncelle\n");
        printf("4. Yazar Listele\n");
        printf("5. Yazar Bilgisi Görüntüle\n");
        
        printf("\n=== ÖÐRENCÝ ÝÞLEMLERÝ ===\n");
        printf("6. Öðrenci Ekle\n");
        printf("7. Öðrenci Sil\n");
        printf("8. Öðrenci Güncelle\n");
        printf("9. Öðrenci Listele\n");
        printf("10. Öðrenci Bilgisi Görüntüle\n");
        printf("11. Kitap Teslim Etmemiþ Öðrencileri Listele\n");
        printf("12. Cezalý Öðrencileri Listele\n");
        
        printf("\n=== KÝTAP ÝÞLEMLERÝ ===\n");
        printf("13. Kitap Ekle\n");
        printf("14. Kitap Sil\n");
        printf("15. Kitap Güncelle\n");
        printf("16. Kitap Listele\n");
        printf("17. Kitap Bilgisi Görüntüle\n");
        printf("18. Raftaki Kitaplarý Listele\n");
        printf("19. Zamanýnda Teslim Edilmeyen Kitaplarý Listele\n");
        printf("20. Kitap Ödünç Al\n");
        printf("21. Kitap Teslim Et\n");
        
        printf("\n=== KÝTAP-YAZAR ÝÞLEMLERÝ ===\n");
        printf("22. Kitap-Yazar Ýliþkisi Ekle\n");
        printf("23. Kitap-Yazar Ýliþkisi Sil\n");
        printf("24. Kitabýn Yazarýný Güncelle\n");
        
        printf("\n0. Çýkýþ\n");
        printf("Seçiminizi yapýn: ");
        scanf("%d", &secim);
        
        switch(secim) {
            case 1: yazarEkle(data); break;
            case 2: yazarSil(data); break;
            case 3: yazarGuncelle(data); break;
            case 4: yazarListele(data); break;
            case 5: yazarBilgiGoruntule(data); break;
            case 6: ogrenciEkle(data); break;
            case 7: ogrenciSil(data); break;
            case 8: ogrenciGuncelle(data); break;
            case 9: ogrenciListele(data); break;
            case 10: ogrenciBilgiGoruntule(data); break;
            case 11: kitapTeslimEtmemisOgrencileriListele(data); break;
            case 12: cezaliOgrencileriListele(data); break;
            case 13: kitapEkle(data); break;
            case 14: kitapSil(data); break;
            case 15: kitapGuncelle(data); break;
            case 16: kitapListele(data); break;
            case 17: kitapBilgiGoruntule(data); break;
            case 18: raftakiKitaplariListele(data); break;
            case 19: zamanindaTeslimEdilmeyenKitaplariListele(data); break;
            case 20: kitapOduncAl(data); break;
            case 21: kitapTeslimEt(data); break;
            case 22: kitapYazarEkle(data); break;
            case 23: kitapYazarSil(data); break;
            case 24: kitabinYazariniGuncelle(data); break;
            case 0:
                printf("Program sonlandýrýlýyor...\n");
                devam = 0;
                break;
            default:
                printf("Geçersiz seçim!\n");
                break;
        }
    }
}

int main() {
	 setlocale(LC_ALL, "Turkish");
    KutuphaneData data;
    dataInitialize(&data);
    
    printf("Kütüphane Otomasyon Sistemi Baþlatýlýyor...\n");
    dosyalardanVerileriYukle(&data);
    printf("Veriler dosyalardan yüklendi.\n");
    
    menu(&data);
    
    dataCleanup(&data);
    printf("Program sonlandýrýldý.\n");
    
    return 0;
}
