#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct Node
{
    string del;
    bool kraj = false;
    vector<Node*> deca;
    Node(string s) { del = s; }
};

int zaednicki(const string& a, const string& b)
{
    int i = 0;
    while (i < a.size() && i < b.size() && a[i] == b[i])
        i++;
    return i;
}

void dodadi(Node* jazol, string zbor)
{
    if (zbor.empty())
    {
        jazol->kraj = true;
        return;
    }
    for (int i = 0; i < jazol->deca.size(); i++)
    {
        Node* dete = jazol->deca[i];
        int k = zaednicki(dete->del, zbor);
        if (k == 0) continue;
        if (k == dete->del.size())
        {
            dodadi(dete, zbor.substr(k));
            return;
        }
        Node* nov = new Node(dete->del.substr(0, k));
        dete->del = dete->del.substr(k);
        nov->deca.push_back(dete);
        jazol->deca[i] = nov;
        dodadi(nov, zbor.substr(k));
        return;
    }
    Node* nov = new Node(zbor);
    nov->kraj = true;
    jazol->deca.push_back(nov);
}

void pecati(Node* jazol, string zbor)
{
    if (jazol->kraj) cout << zbor << '\n';
    for (Node* dete : jazol->deca)
        pecati(dete, zbor + dete->del);
}

bool autocomplete(Node* jazol, string prefiks, string zbor)
{
    if (prefiks.empty())
    {
        pecati(jazol, zbor);
        return true;
    }
    for (Node* dete : jazol->deca)
    {
        int k = zaednicki(dete->del, prefiks);
        if (k == prefiks.size())
        {
            pecati(dete, zbor + dete->del);
            return true;
        }
        if (k == dete->del.size())
            return autocomplete(dete, prefiks.substr(k), zbor + dete->del);
    }
    return false;
}

void oslobodi(Node* jazol)
{
    for (Node* dete : jazol->deca) oslobodi(dete);
    delete jazol;
}

// Pretvoranje na latinica vo makedonska kirilica (UTF-8).
string kirilica(string s)
{
    string latin = "abvgdezijklmnoprstufhc";
    string bukvi[] = {"а","б","в","г","д","е","з","и","ј","к","л","м","н","о","п","р","с","т","у","ф","х","ц"};
    string dvojni[] = {"dzh","zh","ch","sh","gj","kj","lj","nj","dz"};
    string posebni[] = {"џ","ж","ч","ш","ѓ","ќ","љ","њ","ѕ"};
    string rezultat;
     for (int i = 0; i < s.size(); )
    {
        bool najden = false;
        for (int j = 0; j < 9; j++)
        {
            if (s.compare(i, dvojni[j].size(), dvojni[j]) == 0)
            {
                rezultat += posebni[j];
                i += dvojni[j].size();
                najden = true;
                break;
            }
        }
        if (najden) continue;
        size_t k = latin.find(s[i]);
        if (k != string::npos) rezultat += bukvi[k];
        else rezultat += s[i];
        i++;
    }
    return rezultat;
}

#ifdef _WIN32
// Windows Unicode -> UTF-8.
string voUTF8(const wstring& s)
{
    if (s.empty()) return "";
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return "";
    string rezultat(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), &rezultat[0], n, nullptr, nullptr);
    return rezultat;
}
#endif

bool vnesi(string& s)
{
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(h, &mode))
    {
        // Vistinska Windows konzola: citame direktno Unicode.
        wchar_t tekst[4096];
        DWORD n = 0;
        if (!ReadConsoleW(h, tekst, 4096, &n, nullptr) || n == 0) return false;
        s = voUTF8(wstring(tekst, n));
    }
    else
#endif
    {
        // CLion Run konzola ili preusmeren vlez.
        if (!getline(cin, s)) return false;
#ifdef _WIN32
        if (!s.empty() && MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), (int)s.size(), nullptr, 0) == 0)
        {
            int n = MultiByteToWideChar(1251, 0, s.data(), (int)s.size(), nullptr, 0);
            if (n > 0)
            {
                wstring tekst(n, L'\0');
                MultiByteToWideChar(1251, 0, s.data(), (int)s.size(), &tekst[0], n);
                s = voUTF8(tekst);
            }
        }
#endif
    }
    size_t pocetok = s.find_first_not_of(" \t\r\n");
    if (pocetok == string::npos) s = "";
    else s = s.substr(pocetok, s.find_last_not_of(" \t\r\n") - pocetok + 1);
    return true;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    ifstream datoteka("dictionary.txt");
    if (!datoteka)
    {
        cout << "Datotekata ne e pronajdena!\n";
        return 1;
    }
    Node* koren = new Node("");
    string zbor;
    int brojac = 0;
    while (datoteka >> zbor)
    {
        if (brojac == 0 && zbor.compare(0, 3, "\xEF\xBB\xBF") == 0)
            zbor.erase(0, 3);
        if (zbor.empty()) continue;
        dodadi(koren, zbor);
        brojac++;
    }
    cout << "Uspesno vcitani zborovi: " << brojac << '\n';
    string prefiks;
    while (true)
    {
        cout << "Vnesi prefiks (kirilica ili latinica, 0 za kraj): " << flush;
        if (!vnesi(prefiks) || prefiks == "0") break;
        if (prefiks.empty()) continue;
        if (prefiks.find('?') != string::npos)
        {
            cout << "Konzolata ne ja prenese kirilicata. Vnesi na latinica.\n";
            continue;
        }
        prefiks = kirilica(prefiks);
        if (!autocomplete(koren, prefiks, ""))
            cout << "Nema predlozi.\n";
    }
    oslobodi(koren);
    return 0;
}
