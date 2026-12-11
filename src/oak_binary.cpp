#include <iostream>
#include <stack>
#include <conio.h>
using namespace std;

class Simpul
{
public:
    int iData;
    double dData;
    Simpul *pAnakKiri;
    Simpul *pAnakKanan;

    Simpul() : iData(0), dData(0.0), pAnakKiri(NULL), pAnakKanan(NULL)
    {
    }

    ~Simpul()
    {
        cout << "X-" << iData << " ";
    }

    void tampilSimpul()
    {
        cout << "{" << iData << ", " << dData << "} ";
    }
};

class Pohon
{
private:
    Simpul *pAkar;

public:
    Pohon() : pAkar(NULL)
    {
    }

    Simpul *cari(int kunci)
    {
        Simpul *pSkrg = pAkar;
        while (pSkrg->iData != kunci)
        {
            if (kunci < pSkrg->iData)
                pSkrg = pSkrg->pAnakKiri;
            else // atau ke kanan
                pSkrg = pSkrg->pAnakKanan;

            if (pSkrg == NULL)
                return NULL;
        }

        return pSkrg;
    } // akhir cari ()

    void sisip(int id, double dd)
    {
        Simpul *SimpulBaru = new Simpul;
        SimpulBaru->iData = id;
        SimpulBaru->dData = dd;

        if (pAkar == NULL)
            pAkar = SimpulBaru;
        else // akar ditempati
        {
            Simpul *pSkrg = pAkar;
            Simpul *pInduk;
            while (true)
            {
                pInduk = pSkrg;
                if (id < pSkrg->iData) // ke kiri?
                {
                    pSkrg = pSkrg->pAnakKiri;
                    if (pSkrg == NULL)
                    { // sisip di kiri
                        pInduk->pAnakKiri = SimpulBaru;
                        return;
                    }
                }

                else // atau ke kanan?
                {
                    pSkrg = pSkrg->pAnakKanan;
                    if (pSkrg == NULL) // jika di akhir
                    {
                        // sisip di kanan
                        pInduk->pAnakKanan = SimpulBaru;
                        return;
                    }
                }
            } // akhir while
        } // akhir else tidak di akar
    }

    void jelajah(int tipeJelajah)
    {
        switch (tipeJelajah)
        {
        case 1:
            cout << "\nPenjelajahan Preorder: ";
            preOrder(pAkar);
            break;
        case 2:
            cout << "\nPenjelajahan Inorder: ";
            inOrder(pAkar);
            break;
        case 3:
            cout << "\nPenjelajahan Postorder: ";
            postOrder(pAkar);
            break;
        }
        cout << endl;
    }

    void preOrder(Simpul *pAkarLokal)
    {
        if (pAkarLokal != NULL)
        {
            cout << pAkarLokal->iData << " ";
            preOrder(pAkarLokal->pAnakKiri);
            preOrder(pAkarLokal->pAnakKanan);
        }
    }

    void inOrder(Simpul *pAkarLokal)
    {
        if (pAkarLokal != NULL)
        {
            inOrder(pAkarLokal->pAnakKiri);
            cout << pAkarLokal->iData << " ";
            inOrder(pAkarLokal->pAnakKanan);
        }
    }

    void postOrder(Simpul *pAkarLokal)
    {
        if (pAkarLokal != NULL)
        {
            postOrder(pAkarLokal->pAnakKiri);
            postOrder(pAkarLokal->pAnakKanan);
            cout << pAkarLokal->iData << " ";
        }
    }

    void tampilPohon()
    {
        stack<Simpul *> tumpukan;
        tumpukan.push(pAkar);
        int jumSpasi = 32;
        bool apaBarisKosong = false;
        cout << "......................................";
        cout << endl;

        while (apaBarisKosong == false)
        {
            stack<Simpul *> tumpukanLokal;
            apaBarisKosong = true;

            for (int j = 0; j < jumSpasi; j++)
                cout << " ";

            while (tumpukan.empty() == false)
            {
                Simpul *temp = tumpukan.top();
                tumpukan.pop();

                if (temp != NULL)
                {
                    cout << temp->iData;
                    tumpukanLokal.push(temp->pAnakKiri);
                    tumpukanLokal.push(temp->pAnakKanan);

                    if (temp->pAnakKiri != NULL || temp->pAnakKanan != NULL)
                        apaBarisKosong = false;
                }

                else
                {
                    cout << "--";
                    tumpukanLokal.push(NULL);
                    tumpukanLokal.push(NULL);
                }

                for (int j = 0; j < jumSpasi * 2 - 2; j++)
                    cout << " ";
            }

            cout << endl;
            jumSpasi /= 2;

            while (tumpukanLokal.empty() == false)
            {
                tumpukan.push(tumpukanLokal.top());
                tumpukanLokal.pop();
            }
        }
        cout << "........................................";
        cout << endl;
    } // akhir tampian

    void hapus()
    {
        hapusRekursif(pAkar);
    } // mulai dari akar

    void hapusRekursif(Simpul *pAkarLokal)
    {
        if (pAkarLokal != NULL)
        {
            hapusRekursif(pAkarLokal->pAnakKiri);
            hapusRekursif(pAkarLokal->pAnakKanan);
            delete pAkarLokal;
        }
    }
}; // akhir kelas

int main()
{
    int nilai;
    char pilihan = NULL;
    Simpul *ditemukan;

    Pohon pohon;
    pohon.sisip(50, 5.0);
    pohon.sisip(25, 2.5);
    pohon.sisip(75, 7.5);
    pohon.sisip(12, 1.2);
    pohon.sisip(37, 3.7);
    pohon.sisip(43, 4.3);
    pohon.sisip(30, 3.0);
    pohon.sisip(33, 3.3);
    pohon.sisip(87, 8.7);
    pohon.sisip(93, 9.3);
    pohon.sisip(97, 9.7);

    while (pilihan != 'k') // interaksi
    {
        cout << "Masukkan huruf pertama dari ";
        cout << "tampil, sisip, cari, jelajah, atau keluar: ";
        cin >> pilihan;

        switch (pilihan)
        {
        case 't':
            pohon.tampilPohon();
            break;

        case 's': // menyisipkan simpul
            cout << "Masukkan nilai yang akan disisipkan: ";
            cin >> nilai;
            pohon.sisip(nilai, nilai + 0.9);
            break;

        case 'c': // mencari
            cout << "Masukkan nilai yang akan dicari: ";
            cin >> nilai;
            ditemukan = pohon.cari(nilai);

            if (ditemukan != NULL)
            {
                cout << "Ditemukan: ";
                ditemukan->tampilSimpul();
                cout << endl;
            }
            else
                cout << "Tidak ditemukan" << nilai << endl;
            break;

        case 'j': // menjelajah Pohon
            cout << "Masukkan tipe jelajah (1 = preorder, " << "2 = inorder, 3 = postorder) : ";
            cin >> nilai;
            pohon.jelajah(nilai);
            break;

        case 'k': // keluar
            pohon.hapus();
            cout << endl;
            break;

        default:
            cout << "Entri tak valid\n";
        } // akhir
    }
    getch();
    return 0;
}