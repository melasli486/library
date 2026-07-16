#include <iostream>
#include <string>

using namespace std;

const int MAX_KAPASITE = 10;

struct Tarih {
    int gun, ay, yil;
};

class Uye {
public:
    int uyeNo, kitapNo;
    string ad, soyad, telefon;
    Tarih kayitTarihi;
    bool oduncAldiMi;
    
    static int toplamUyeSayisi;

    Uye(int no, string isim, string soyisim, string tel, Tarih tarih) {
        uyeNo = no;
        ad = isim;
        soyad = soyisim;
        telefon = tel;
        kayitTarihi = tarih;
        oduncAldiMi = false;
        kitapNo = 0;
        toplamUyeSayisi++;
    }

    ~Uye() {
        cout << "\ndestructor calisti: " << ad << " " << soyad << " isimli nesne silindi.";
    }

    void oduncAl(int alinanKitapNo) {
        oduncAldiMi = true;
        kitapNo = alinanKitapNo;
    }

    void bilgileriGoster() {
        cout << "No: " << uyeNo << " | Ad Soyad: " << ad << " " << soyad
            << " | Durum: " << (oduncAldiMi ? "kitap aldi" : "kitap almadi") << endl;
    }
};

class Kitap {
public:
    int kitapNo;
    string kitapAdi, yazar;
    int kopyaSayisi, mevcutKopyaSayisi;

    static int toplamKitapSayisi;


    Kitap() {
        kitapNo = 0;
        kopyaSayisi = 0;
        mevcutKopyaSayisi = 0;
    }

    Kitap(int no, string ad, string yazarAd, int kopya) {
        kitapNo = no;
        kitapAdi = ad;
        yazar = yazarAd;
        kopyaSayisi = kopya;
        mevcutKopyaSayisi = kopya;
        toplamKitapSayisi++;
    }

    ~Kitap() {
        if (kitapNo != 0)
            cout << "\ndestructor calisti: " << kitapAdi << " nesnedi silindi.";
    }

    void bilgileriGoster() {
        cout << "No: " << kitapNo << " | Ad: " << kitapAdi
            << " | Stok: " << mevcutKopyaSayisi << " / " << kopyaSayisi << endl;
    }
};

int Uye::toplamUyeSayisi = 0;
int Kitap::toplamKitapSayisi = 0;

int main() {
   
    Uye* uyeler[MAX_KAPASITE];
    Kitap* kitaplar[MAX_KAPASITE];

  
    for (int i = 0; i < MAX_KAPASITE; i++) {
        uyeler[i] = nullptr;
        kitaplar[i] = nullptr;
    }

    int uyeSayac = 0;
    int kitapSayac = 0;
    int secim = 0;

    while (secim != 8) {
        cout << "KUTUPHANE YONETIM SISTEMI" << endl;
        cout << "1. Yeni uye ekleme" << endl;
        cout << "2. Yeni kitap ekleme" << endl;
        cout << "3. Kitabi uyeye odunc verme" << endl;
        cout << "4. Tum uyeleri listeleme" << endl;
        cout << "5. Tum kitaplari listeleme" << endl;
        cout << "6. Odunc bilgileri goruntuleme" << endl;
        cout << "7. Toplam nesne sayilari" << endl;
        cout << "8. Cikis" << endl;
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Gecersiz giris, sayi girmeniz gerek." << endl;
            continue;
        }

        if (secim == 1) {
            if (uyeSayac < MAX_KAPASITE) {
                int no; 
                string ad, soy, tel; 
                Tarih t;
                cout << "Uye numarasi girin: "; cin >> no;
                cout << "Ad Soyad: "; cin >> ad >> soy;
                cout << "Telefon: "; cin >> tel;
                cout << "Kayit Tarihi (G A Y): "; cin >> t.gun >> t.ay >> t.yil;

                uyeler[uyeSayac] = new Uye(no, ad, soy, tel, t);
                uyeSayac++;
                cout << "Uye eklendi." << endl;
            }
            else cout << "Kapasite dolu" << endl;
        }
        else if (secim == 2) {
            if (kitapSayac < MAX_KAPASITE) {
               
                int no = kitapSayac + 1;
                int kopya; string ad, yazar;

                cout << "Sistemin atadigi kitap numarasi: " << no << endl;
                cin.ignore();
                cout << "Kitap Adi: "; getline(cin, ad);
                cout << "Yazar: "; getline(cin, yazar);
                cout << "Toplam Kopya: "; cin >> kopya;

                kitaplar[kitapSayac] = new Kitap(no, ad, yazar, kopya);
                kitapSayac++;
                cout << "Kitap eklendi." << endl;
            }
            else cout << "Kapasite dolu" << endl;
        }
        else if (secim == 3) {
            int uyeNo, kitapNo;
            cout << "Odunc verilecek uye numarasai: "; cin >> uyeNo;
            cout << "Odunc verilecek kitap numarasi: "; cin >> kitapNo;

            Uye* uPtr = nullptr;
            Kitap* kPtr = nullptr;

            for (int i = 0; i < uyeSayac; i++) if (uyeler[i] && uyeler[i]->uyeNo == uyeNo) uPtr = uyeler[i];
            for (int i = 0; i < kitapSayac; i++) if (kitaplar[i] && kitaplar[i]->kitapNo == kitapNo) kPtr = kitaplar[i];

            if (uPtr && kPtr) {
                if (kPtr->mevcutKopyaSayisi > 0 && !uPtr->oduncAldiMi) {
                    uPtr->oduncAl(kPtr->kitapNo);
                    kPtr->mevcutKopyaSayisi--;
                    cout << "Odunc verme basarili." << endl;
                }
                else if (uPtr->oduncAldiMi) {
                    cout << "Hata: Uye zaten kitap almis" << endl;
                }
                else {
                    cout << "Hata: Kitabin tum kopyalari odunc verilmis" << endl;
                }
            }
            else cout << "Kayit bulunamadi" << endl;
        }
        else if (secim == 4) {
            for (int i = 0; i < uyeSayac; i++) if (uyeler[i]) uyeler[i]->bilgileriGoster();
        }
        else if (secim == 5) {
            for (int i = 0; i < kitapSayac; i++) if (kitaplar[i]) kitaplar[i]->bilgileriGoster();
        }
        else if (secim == 6) {
            for (int i = 0; i < uyeSayac; i++) {
                if (uyeler[i] && uyeler[i]->oduncAldiMi) {
                    cout << "Uye: " << uyeler[i]->ad << " " << uyeler[i]->soyad
                        << " -> aldigi kitap numarasi: " << uyeler[i]->kitapNo << endl;
                }
            }
        }
        else if (secim == 7) {
            cout << "Toplam uye nesnesi : " << Uye::toplamUyeSayisi << endl;
            cout << "Toplam kitap nesnedi: " << Kitap::toplamKitapSayisi << endl;
        }
    }

    for (int i = 0; i < uyeSayac; i++) {
        if (uyeler[i] != nullptr) delete uyeler[i];
    }
    for (int i = 0; i < kitapSayac; i++) {
        if (kitaplar[i] != nullptr) delete kitaplar[i];
    }
    return 0;
}