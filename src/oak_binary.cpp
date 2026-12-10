//Mendemonstrasikan pohon biner
#include<iostream>
#include<stack>
#include<conio.h>
using namespace std;

class Simpul
{
    public:
        int iData;
        double dData;
        Simpul* pAnakKiri;
        Simpul* pAnakKanan;

        //konstruktor

        Simpul() : iData(0), dData(0.0), pAnakKiri(NULL), pAnakKanan(NULL)
        { }
        
        ~Simpul ()
        { cout << "X-" << iData << " "; }

        void tampilSimpul()
        {
            cout << "{" << iData << ", " << dData << "} ";
        }
};

class Pohon
{
    private:
        Simpul* pAkar;

    public:
        Pohon() : pAkar(NULL)
        { }

        Simpul* cari(int kunci)
        {
            Simpul* pSkrg = pAkar;
            while(pSkrg->iData != kunci)
            {
                if(kunci < pSkrg->iData)
                    pSkrg = pSkrg->pAnakKiri;
                else //atau ke kanan
                    pSkrg = pSkrg->pAnakKanan;
                
                if(pSkrg == NULL)
                    return NULL;
            }

                return pSkrg;
        } //akhir cari ()

        void sisip(int id, double dd)
        {
            Simpul* SimpulBaru = new Simpul;
            SimpulBaru->iData = id;
            SimpulBaru->dData = dd;

            if(pAkar==NULL)
                pAkar = SimpulBaru;
            else // akar ditempati
            {
                Simpul* pSkrg = pAkar;
                Simpul* pInduk;
                while(true)
                {
                    pInduk = pSkrg;
                    if(id < pSkrg->iData)
                    { // sisip di kiri
                        pInduk->pAnakKiri = SimpulBaru;
                        return;
                    }
                } //akhir if ke kiri

                else //atau ke
                {

                }
            }
        }
};