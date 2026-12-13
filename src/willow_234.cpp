#include <iostream>
#include <conio.h>
using namespace std;

class ItemData
{
    public:
        double dData;
        ItemData() : dData(0.0)
        { }
        ItemData(double dd) : dData(dd)
        { }
        void tampilItem()
        { cout << "/" << dData; }
};

class Simpul
{
    private:
        enum {ORDE=4};
        int jumItem;
        Simpul* pInduk;
        Simpul* arrayAnak[ORDE];
        ItemData* arrayItem[ORDE-1];

    public:
        Simpul () : jumItem(0)
        {
            for(int j=0; j<ORDE; j++) //instal
                    arrayAnak[j] = NULL;
            for(int k = 0; k<ORDE-1; k++)
                    arrayItem[k] = NULL;
        }

        void hubungKeAnak(int noAnak, Simpul* pAnak)
        {
            arrayAnak[noAnak] = pAnak;
            if(pAnak != NULL)
                pAnak->pInduk = this;
        }

        Simpul* diskonekAnak(int noAnak)
        {
            Simpul* pSimpulTemp = arrayAnak[noAnak];
            arrayAnak[noAnak] = NULL;
            return pSimpulTemp;
        }

        Simpul* bacaAnak(int noAnak)
        { return arrayAnak[noAnak]; }
        Simpul* bacaInduk()
        { return pInduk; }

        bool apaDaun()
        { return (arrayAnak[0]==NULL) ? true : false; }

        int bacaJumItem()
        { return jumItem; }

        ItemData bacaItem(int indeks)
        { return *( arrayItem[indeks] ); }

        bool apaPenuh()
        { return (jumItem==ORDE-1) ? true : false; }

        int cariItem(double kunci)
        {
            for(int j=0; j<ORDE-1; j++)
        }
};