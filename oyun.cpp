#include <iostream>
#include <random>
#include <string>
#include <cmath>
#include <limits>
#include <algorithm>
#include <set>
#include <ctime> 

using namespace std;

int rastgeleSayi(int hane) {
    mt19937 gen(time(0)); 
    uniform_int_distribution<> uretici;

    if (hane == 3)
        uretici = uniform_int_distribution<>(100, 999);
    else if (hane == 4)
        uretici = uniform_int_distribution<>(1000, 9999);
    else if (hane == 5)
        uretici = uniform_int_distribution<>(10000, 99999);
    else {
        cout << "Hatali giris! Hane sayisi 3, 4 veya 5 olmali." << endl;
        return -1;
    }

    int _sayi;
    while (true) {
        _sayi = uretici(gen);
        set<int> rakamlar; 		
        int temp = _sayi;
        while (temp > 0) {
            rakamlar.insert(temp % 10);
            temp /= 10;
        }
        if ((int)rakamlar.size() == hane)
            break;
    }
    cout << "Rastgele " << hane << " haneli sayi: " << _sayi << endl;
    return _sayi;
}

string tahminKontrol(int hedefSayi, int tahminSayi, int hane) { 
    string hedef = to_string(hedefSayi);
    string tahmin = to_string(tahminSayi);
    
    int artiPuan = 0; 
    int eksiPuan = 0; 

    string hedefRakam = hedef;
    string tahminRakam = tahmin;
    
    for (int i = 0; i < hane; ++i) {
        if (hedefRakam[i] == tahminRakam[i]) {
            artiPuan++;
            hedefRakam[i] = ' '; 
            tahminRakam[i] = ' ';
        }
    }

    for (int i = 0; i < hane; ++i) { 
        if (tahminRakam[i] != ' ') { 
            for (int j = 0; j < hane; ++j) { 
                if (hedefRakam[j] != ' ') {
                    if (tahminRakam[i] == hedefRakam[j]) {
                        eksiPuan++;
                        hedefRakam[j] = ' '; 
                        break; 
                    }
                }
            }
        }
    }
    
    string sozluAciklama = "";
    
    if (artiPuan > 0)
        sozluAciklama += to_string(artiPuan) + " rakam dogru ve yeri dogru. ";
    
    if (eksiPuan > 0)
        sozluAciklama += to_string(eksiPuan) + " rakam dogru ancak yeri yanlis.";
    
    if (artiPuan == 0 && eksiPuan == 0)
        sozluAciklama = "Hicbir rakam dogru degil.";
    
    string puan = "Tahmin: " + tahmin + " --> +" + to_string(artiPuan) + " | -" + to_string(eksiPuan);
    
    return sozluAciklama + "\n" + puan;
}

int main() {
    int hane;
    cout << "Kac haneli sayi tahmin edeceksiniz? (3, 4 veya 5): " << endl;
    while (!(cin >> hane) || hane < 3 || hane > 5) {
        cout << "Gecersiz. Lutfen 3, 4 veya 5 girin: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int hedefSayi = rastgeleSayi(hane);
    cout << "\nSayi uretildi. Tahmine basla!" << endl;

    int tahmin;
    int denemeSayisi = 0;

    while (denemeSayisi < 10) { 
        denemeSayisi++;
        cout << "Tahmininizi girin: ";

        if (!(cin >> tahmin)) { 
            cout << "Gecersiz giris. Lutfen bir sayi girin." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            denemeSayisi--; 
            continue;
        }

        string tahminStr = to_string(tahmin);
        if (tahminStr.length() != hane) {
            cout << "Lutfen tam " << hane << " haneli sayi giriniz." << endl;
            denemeSayisi--; 
            continue;
        }

        set<char> benzersizRakamlar(tahminStr.begin(), tahminStr.end());
        if (benzersizRakamlar.size() != tahminStr.length()) {
            cout << "Rakamlar birbirinden farkli olmali." << endl;
            denemeSayisi--;
            continue;
        }

        if (tahmin == hedefSayi) {
            cout << "\n Tebrikler! " << denemeSayisi << ". denemede sayiyi buldunuz" << endl;
            break; 
        } 
        else {
            string sonuc = tahminKontrol(hedefSayi, tahmin, hane);
            cout << "\n" << sonuc << "\n";
        }

        if (denemeSayisi == 10) {
            cout << "\n 10 hakkiniz bitti. Dogru sayi: " << hedefSayi << endl;
        }
    }

    return 0;
}

