
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#define MAX_DISPOZITIVE 20
using namespace std;

class Dispozitiv 
{
protected:
    int id;       
    char* nume;         
    char* locatie;
    int stare;          // 0 = OPRIT, 1 = PORNIT

public:
    
    Dispozitiv();
    Dispozitiv(int idNou, const char* numeNou, const char* locatieNoua);
	virtual ~Dispozitiv();// Destructor Virtual obligatoriu la mostenire
    void porneste();
    void opreste();
    const char* getLocatie();
    virtual void afisare() = 0; // Metoda pur virtuala 
    friend void diagnoza(Dispozitiv& d);
};


// Constructor Implicit
Dispozitiv::Dispozitiv() : id(0)
{ 
    nume = new char[15];
    strcpy(nume, "Necunoscut");
    locatie = new char[15];
    strcpy(locatie, "Fara Locatie");
    stare = 0;
}

// Constructor cu Parametri
Dispozitiv::Dispozitiv(int idNou, const char* numeNou, const char* locatieNoua) : id(idNou)
{
    
    nume = new char[strlen(numeNou) + 1];
    strcpy(nume, numeNou);
    locatie = new char[strlen(locatieNoua) + 1];
    strcpy(locatie, locatieNoua);
    stare = 0;
}


Dispozitiv::~Dispozitiv() {
    // Eliberam memoria alocata dinamic
    if (nume != NULL) delete[] nume;
    if (locatie != NULL) delete[] locatie;
}


void Dispozitiv::porneste() 
{
    stare = 1;
    cout << " -> " << nume << " a fost PORNIT." << endl;
}

void Dispozitiv::opreste() 
{
    stare = 0;
    cout << " -> " << nume << " a fost OPRIT." << endl;
}

const char* Dispozitiv::getLocatie() {
    return locatie;
}


void diagnoza(Dispozitiv& d) 
{
    cout << "\n--- RAPORT DIAGNOZA ---" << endl;
    cout << "ID: " << d.id << " | Nume: " << d.nume << endl;
    cout << "Stare: " << (d.stare == 1 ? "ON" : "OFF") << endl;
    cout << "Locatie: " << d.locatie << endl;
    cout << "-----------------------\n" << endl;
}


// Clasa BecInteligent derivata din Dispozitiv

class BecInteligent : public Dispozitiv 
{
private:
    int intensitate;
    char* culoare;

public:
    BecInteligent();
    BecInteligent(int id, const char* nume, const char* loc, int intensitate, const char* col);
    ~BecInteligent();
    void afisare(); 
    void setIntensitate(int i) { intensitate = i; }
};


BecInteligent::BecInteligent() : Dispozitiv() 
{
    this->intensitate = 0;
    this->culoare = new char[4];
    strcpy(this->culoare, "Alb");
}

BecInteligent::BecInteligent(int id,const char* nume,const char* loc, int intensitate, const char* col) : Dispozitiv(id, nume, loc) 
{
    this->intensitate = intensitate;
    this->culoare = new char[strlen(col) + 1];
    strcpy(this->culoare, col);
}

BecInteligent::~BecInteligent() 
{
    if (this->culoare != NULL) {
        delete[] this->culoare;
    }
    cout << "Destructor BecInteligent apelat." << endl;
}

void BecInteligent::afisare() 
{
    cout << "Bec: " << nume << " (" << locatie << "), Culoare: " << culoare
        << ", Intensitate: " << intensitate << "%" << endl;
}


// Clasa BandaLED derivata din Dispozitiv

class BandaLED : public Dispozitiv 
{
private:
    int lungime;
    int nrLeduri;

public:
    BandaLED();
    BandaLED(int id, const char* nume,const char* loc, int lung, int nr);
    ~BandaLED();
    BandaLED operator+(const BandaLED& altaBanda);
    void afisare();
};


BandaLED::BandaLED() : Dispozitiv() 
{
    this->lungime = 0;
    this->nrLeduri = 0;
}

BandaLED::BandaLED(int id,const char* nume,const char* loc, int lung, int nr) : Dispozitiv(id, nume, loc) 
{
    this->lungime = lung;
    this->nrLeduri = nr;
}

BandaLED::~BandaLED() 
{
    cout << "Destructor BandaLED apelat." << endl;
}

BandaLED BandaLED::operator+(const BandaLED& altaBanda) 
{
  
    BandaLED rezultat;

    rezultat.lungime = this->lungime + altaBanda.lungime;
    rezultat.nrLeduri = this->nrLeduri + altaBanda.nrLeduri;

    return rezultat;
}

void BandaLED::afisare() 
{
    cout << "Banda LED: " << nume << " la " << locatie
        << " | Lungime: " << lungime << "m | LED-uri: " << nrLeduri << endl;
}

// Clasa IntrerupatorInteligent derivata din Dispozitiv

class IntrerupatorInteligent : public Dispozitiv 
{
private:
    int nivelBaterie; // Procentaj 0-100

public:
    // Declaratiile metodelor
    IntrerupatorInteligent();
    IntrerupatorInteligent(int id, const char* nume, const char* loc, int bat);
    ~IntrerupatorInteligent();

    void afisare();
    void verificaBaterie();
};


IntrerupatorInteligent::IntrerupatorInteligent() : Dispozitiv() {
    this->nivelBaterie = 100; 
}


IntrerupatorInteligent::IntrerupatorInteligent(int id, const char* nume, const char* loc, int bat)
    : Dispozitiv(id, nume, loc) {
    this->nivelBaterie = bat;
}


IntrerupatorInteligent::~IntrerupatorInteligent() 
{
    cout << "Destructor IntrerupatorInteligent apelat." << endl;
}


void IntrerupatorInteligent::afisare() 
{
    cout << "Intrerupator: " << nume << " (" << locatie << ")"
        << " | Baterie: " << nivelBaterie << "%" << endl;
}

void IntrerupatorInteligent::verificaBaterie() 
{
    if (this->nivelBaterie < 20) {
        cout << "ALERTA: Baterie critica la " << nume << "! (" << nivelBaterie << "%)" << endl;
    }
    else {
        cout << "Status baterie OK la " << nume << "." << endl;
    }
}


//Clasa SenzorPrezenta derivata din Dispozitiv

class SenzorPrezenta : public Dispozitiv 
{
private:
    int razaActiune; 

public:
    SenzorPrezenta();
    SenzorPrezenta(int, const char*, const char*, int);
    ~SenzorPrezenta();
    void afisare();
    int detecteazaMiscare();
};

SenzorPrezenta::SenzorPrezenta() : Dispozitiv() 
{
    this->razaActiune = 0;
}

SenzorPrezenta::SenzorPrezenta(int id, const char* n, const char* l, int r) : Dispozitiv(id, n, l)
{
    this->razaActiune = r;
}

SenzorPrezenta::~SenzorPrezenta() 
{
    cout << "Destructor SenzorPrezenta apelat." << endl;
}

void SenzorPrezenta::afisare() 
{
    cout << "Senzor Prezenta: " << nume << " | Locatie: " << locatie
        << " | Raza: " << razaActiune << "m" << endl;
}

int SenzorPrezenta::detecteazaMiscare() 
{
    if (stare == 1) {
        cout << "Senzor " << nume << ": Miscare detectata!" << endl;
        return 1;
    }
    else {
        cout << "Senzor " << nume << ": Nicio miscare (sau e oprit)." << endl;
        return 0;
    }
}


// Clasa SenzorLuminozitate derivata din Dispozitiv

class SenzorLuminozitate : public Dispozitiv 
{
private:
    int lumeniCurenti; 

public:
    SenzorLuminozitate();
    SenzorLuminozitate(int, const char*, const char*, int);
    ~SenzorLuminozitate();
    int operator>(const SenzorLuminozitate&);
    void afisare();
};

SenzorLuminozitate::SenzorLuminozitate() : Dispozitiv() 
{
    this->lumeniCurenti = 0;
}

SenzorLuminozitate::SenzorLuminozitate(int id, const char* n, const char* l, int lum) : Dispozitiv(id, n, l)
{
    this->lumeniCurenti = lum;
}

SenzorLuminozitate::~SenzorLuminozitate() 
{
    cout << "Destructor SenzorLuminozitate apelat." << endl;
}

// Supraincarcarea operatorului >
// Returneaza 1 daca senzorul curent (this) are mai multi lumeni decat celalalt (s)
int SenzorLuminozitate::operator>(const SenzorLuminozitate& s) {
    if (this->lumeniCurenti > s.lumeniCurenti) {
        return 1;
    }
    else {
        return 0;
    }
}

void SenzorLuminozitate::afisare() {
    cout << "Senzor Lumina: " << nume << " | Locatie: " << locatie
        << " | Luminozitate: " << lumeniCurenti << " lumeni" << endl;
}


// interfata clasei Utilizator

class Utilizator 
{
private:
    char* username;
    char* password;

public:
    Utilizator();
    Utilizator(const char*, const char*);
    Utilizator(const Utilizator&);
    ~Utilizator();
    Utilizator& operator=(const Utilizator&);
    int operator==(const Utilizator&) const;
    void afisare();
};


Utilizator::Utilizator() 
{
    this->username = new char[6];
    strcpy(this->username, "Guest");
    this->password = new char[1]; // sir vid
    strcpy(this->password, "");
}

Utilizator::Utilizator(const char* u, const char* p) 
{
    this->username = new char[strlen(u) + 1];
    strcpy(this->username, u);
    this->password = new char[strlen(p) + 1];
    strcpy(this->password, p);
}

// Se apeleaza cand scrii: Utilizator u2 = u1;
Utilizator::Utilizator(const Utilizator& sursa) 
{
    this->username = new char[strlen(sursa.username) + 1];
    strcpy(this->username, sursa.username);
    this->password = new char[strlen(sursa.password) + 1];
    strcpy(this->password, sursa.password);
}

Utilizator::~Utilizator() 
{
    if (this->username != NULL) delete[] this->username;
    if (this->password != NULL) delete[] this->password;
    cout << "Destructor Utilizator apelat." << endl;
}

// Operatorul de Atribuire (=)
// Se apeleaza cand scrii: u2 = u1; (cand obiectele exista deja)
Utilizator& Utilizator::operator=(const Utilizator& sursa) 
{
    if (this != &sursa) {
        //Stergem memoria veche 
        if (this->username != NULL) delete[] this->username;
        if (this->password != NULL) delete[] this->password;

        //Alocam memorie noua si copiem datele de la sursa
        this->username = new char[strlen(sursa.username) + 1];
        strcpy(this->username, sursa.username);

        this->password = new char[strlen(sursa.password) + 1];
        strcpy(this->password, sursa.password);
    }
	//returnam obiectul curent 
    return *this;
}

// Verifica daca userul si parola sunt identice

int Utilizator::operator==(const Utilizator& u) const
{
    if (strcmp(this->username, u.username) == 0 && strcmp(this->password, u.password) == 0) 
    {
        return 1;
    }
    return 0;
}

void Utilizator::afisare() 
{
    cout << "User: " << username << " | Pass: ****" << endl;
}


// Clasa OrarSaptamanal

class OrarSaptamanal 
{
private:
    char* ziSaptamana;
    int oraStart;
    int oraStop;

public:
    OrarSaptamanal();
    OrarSaptamanal(const char*, int, int);
    ~OrarSaptamanal();

    void afiseazaOrar();
};

OrarSaptamanal::OrarSaptamanal() 
{
    this->ziSaptamana = new char[10];
    strcpy(this->ziSaptamana, "Luni");
    this->oraStart = 8;
    this->oraStop = 16;
}

OrarSaptamanal::OrarSaptamanal(const char* zi, int start, int stop) 
{
    this->ziSaptamana = new char[strlen(zi) + 1];
    strcpy(this->ziSaptamana, zi);
    this->oraStart = start;
    this->oraStop = stop;
}

OrarSaptamanal::~OrarSaptamanal() 
{
    if (this->ziSaptamana != NULL) {
        delete[] this->ziSaptamana;
    }
    cout << "Destructor OrarSaptamanal apelat." << endl;
}

void OrarSaptamanal::afiseazaOrar() 
{
    cout << "Orar: " << ziSaptamana
        << " | Orele: " << oraStart << ":00 - " << oraStop << ":00" << endl;
}


// Clasa ControlerCentral

class ControlerCentral 
{
private:
    // Tablou static de pointeri catre clasa de baza
    Dispozitiv* listaDispozitive[MAX_DISPOZITIVE];
    int nrDispozitive;

public:
    ControlerCentral();
    ~ControlerCentral();
    void adaugaDispozitiv(Dispozitiv* d);
    void afiseazaToate();
};

ControlerCentral::ControlerCentral() 
{
    this->nrDispozitive = 0;
    for (int i = 0; i < MAX_DISPOZITIVE; i++) 
    {
        this->listaDispozitive[i] = NULL;
    }
}

ControlerCentral::~ControlerCentral() 
{
    cout << "ControlerCentral se inchide. Stergem toate dispozitivele..." << endl;
    for (int i = 0; i < this->nrDispozitive; i++) 
    {
        delete this->listaDispozitive[i];
    }
}

void ControlerCentral::adaugaDispozitiv(Dispozitiv* d) {
    if (this->nrDispozitive < MAX_DISPOZITIVE) {
        this->listaDispozitive[this->nrDispozitive] = d;
        this->nrDispozitive++;
        cout << "Dispozitiv adaugat cu succes in sistem." << endl;
    }
    else {
        cout << "Eroare: Memoria Controlerului este plina!" << endl;
        delete d;
    }
}

void ControlerCentral::afiseazaToate() {
    cout << endl << "=== RAPORT SISTEM SMART HOME ===" << endl;
    if (this->nrDispozitive == 0) {
        cout << "Nu exista dispozitive conectate." << endl;
    }
    else {
        for (int i = 0; i < this->nrDispozitive; i++) {
            cout << "Dispozitiv #" << (i + 1) << ":" << endl;
            // Chiar daca pointerul e de tip 'Dispozitiv*', el va apela functia afisare()
            // specifica obiectului real (Bec, Senzor, etc.)
            this->listaDispozitive[i]->afisare();
        }
    }
    cout << "================================" << endl;
}


int main()
{
    cout << "=== PORNIRE APLICATIE SMART HOME ===" << endl << endl;
    cout << "1. Testare Utilizator (Logica independenta):" << endl;
    Utilizator u1("student", "parola123");
    Utilizator u2 = u1;
    cout << "User original: "; u1.afisare();
    cout << "User copie:    "; u2.afisare();

    if (u1 == u2) 
    {
        cout << "Resultat: Utilizatorii sunt identici." << endl;
    }
    cout << endl;

    ControlerCentral hub;

    cout << "2. Adaugare dispozitive in Controler:" << endl;

    // Adaugam un Bec (folosim new pentru alocare dinamica)
    BecInteligent* bec1 = new BecInteligent(101, "Lustra", "Sufragerie", 80, "Cald");
    bec1->porneste(); // Il pornim manual
    hub.adaugaDispozitiv(bec1);

    // Adaugam un Senzor de Prezenta
    hub.adaugaDispozitiv(new SenzorPrezenta(102, "Senzor Hol", "Hol Intrare", 5));

    // Adaugam un Intrerupator cu baterie slaba
    IntrerupatorInteligent* intrerupator = new IntrerupatorInteligent(103, "Buton", "Dormitor", 15);
    intrerupator->verificaBaterie(); // Testam metoda specifica
    hub.adaugaDispozitiv(intrerupator);

    // ---------------------------------------------------------
    // 3. TESTARE OPERATORI (+ si >)
    // ---------------------------------------------------------
    cout << endl << "3. Testare Operatori:" << endl;

    // a) Banda LED (operator +)
    BandaLED bandaA(201, "Banda Stanga", "TV", 2, 60);
    BandaLED bandaB(202, "Banda Dreapta", "TV", 3, 60);

    // Adunam cele doua benzi intr-una noua
    BandaLED bandaTotala = bandaA + bandaB;
    cout << "Rezultat imbinare benzi: ";
    bandaTotala.afisare(); // Ar trebui sa aiba lungime 5 si 120 leduri

    // b) Senzor Luminozitate (operator >)
    SenzorLuminozitate s1(301, "Senzor Ext", "Gradina", 5000);
    SenzorLuminozitate s2(302, "Senzor Int", "Garaj", 200);

    if (s1 > s2) {
        cout << "Senzorul din Gradina detecteaza mai multa lumina." << endl;
    }

    // Le adaugam si pe acestea in hub (facem copii dinamice ca sa le gestioneze hub-ul)
    // Nota: Aici fac new direct cu datele, e mai simplu pentru exemplu
    hub.adaugaDispozitiv(new SenzorLuminozitate(301, "Senzor Ext", "Gradina", 5000));
    hub.adaugaDispozitiv(new BandaLED(203, "Banda TV Totala", "Living", 5, 120));

    // ---------------------------------------------------------
    // 4. TESTARE FUNCTIE FRIEND (Diagnoza)
    // ---------------------------------------------------------
    cout << endl << "4. Testare Functie Friend:" << endl;
    // Functia diagnoza primeste o referinta la Dispozitiv
    diagnoza(*bec1);

    // ---------------------------------------------------------
    // 5. AFISARE TOTALA (Aici se vede Polimorfismul)
    // ---------------------------------------------------------
    // Hub-ul va parcurge lista si va apela afisare() corect pentru fiecare tip
    hub.afiseazaToate();

    cout << "Sfarsit program. Urmeaza distrugerea obiectelor..." << endl;
    return 0;
    // La return 0 se apeleaza destructorul ControlerCentral care sterge toti pointerii!
}
