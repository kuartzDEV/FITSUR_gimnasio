/* datos.cpp - RESPONSABLE 1
   Tiempo, validaciones, busquedas en el vector y archivo CSV. */
#include "aforo.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstdlib>
#include <cctype>
using namespace std;

/* ---------- Tiempo ---------- */

string fechaActual() {
    time_t t = time(NULL);          // segundos desde 1970
    tm* local = localtime(&t);      // los convierte a fecha y hora local
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", local);
    return string(buf);
}

string horaActual() {
    time_t t = time(NULL);
    tm* local = localtime(&t);
    char buf[6];
    strftime(buf, sizeof(buf), "%H:%M", local);
    return string(buf);
}

/* ---------- Validaciones ---------- */

string recortar(const string& s) {
    size_t i = 0, j = s.size();
    while (i < j && isspace((unsigned char)s[i])) i++;
    while (j > i && isspace((unsigned char)s[j - 1])) j--;
    return s.substr(i, j - i);
}

bool validarFecha(const string& f) {
    if (f.size() != 10 || f[4] != '-' || f[7] != '-') return false;
    for (size_t i = 0; i < f.size(); i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)f[i])) return false;
    }
    int a = atoi(f.substr(0, 4).c_str());
    int m = atoi(f.substr(5, 2).c_str());
    int d = atoi(f.substr(8, 2).c_str());
    if (a < 2000 || a > 2100 || m < 1 || m > 12 || d < 1) return false;

    int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bisiesto = (a % 4 == 0 && a % 100 != 0) || (a % 400 == 0);
    int maxDia = dias[m - 1];
    if (m == 2 && bisiesto) maxDia = 29;
    return d <= maxDia;
}

bool validarHora(const string& h) {
    if (h.size() != 5 || h[2] != ':') return false;
    if (!isdigit((unsigned char)h[0]) || !isdigit((unsigned char)h[1]) ||
        !isdigit((unsigned char)h[3]) || !isdigit((unsigned char)h[4])) return false;
    int hh = atoi(h.substr(0, 2).c_str());
    int mm = atoi(h.substr(3, 2).c_str());
    return hh <= 23 && mm <= 59;
}

bool validarCodigo(string& c) {
    c = recortar(c);
    if (c.size() < 3 || c.size() > 10) return false;
    for (size_t i = 0; i < c.size(); i++) {
        if (!isalnum((unsigned char)c[i])) return false;
        c[i] = (char)toupper((unsigned char)c[i]);
    }
    return true;
}

/* ---------- Busquedas en el vector ---------- */

int contarAdentro(const vector<Registro>& v) {
    int n = 0;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].estado == EN_GIMNASIO) n++;
    return n;
}

int buscarAdentro(const vector<Registro>& v, const string& codigo) {
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].estado == EN_GIMNASIO && v[i].codigo == codigo) return (int)i;
    return -1;
}

int buscarProgramada(const vector<Registro>& v, const string& codigo, const string& fecha) {
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].estado == PROGRAMADA && v[i].codigo == codigo && v[i].fecha == fecha)
            return (int)i;
    return -1;
}

int contarReservasHora(const vector<Registro>& v, const string& fecha, const string& hora) {
    int n = 0;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].fecha == fecha && v[i].horaPrevista != SIN_HORA &&
            v[i].horaPrevista.substr(0, 2) == hora.substr(0, 2)) n++;
    return n;
}

/* ---------- Archivo CSV ---------- */

bool guardar(const vector<Registro>& v) {
    ofstream out(ARCHIVO);
    if (!out) return false;
    for (size_t i = 0; i < v.size(); i++) {
        out << v[i].codigo << ';' << v[i].fecha << ';' << v[i].horaPrevista << ';'
            << v[i].horaEntrada << ';' << v[i].horaSalida << ';' << (int)v[i].estado << '\n';
    }
    return true;
}

void cargar(vector<Registro>& v) {
    ifstream in(ARCHIVO);
    if (!in) return;                       // primera vez: aun no existe
    string linea;
    while (getline(in, linea)) {
        if (!linea.empty() && linea[linea.size() - 1] == '\r')
            linea.erase(linea.size() - 1); // por si el archivo viene de Windows
        if (linea.empty()) continue;

        stringstream ss(linea);
        string campo[6];
        int n = 0;
        while (n < 6 && getline(ss, campo[n], ';')) n++;
        if (n < 6) continue;               // linea danada: se ignora

        int e = atoi(campo[5].c_str());
        if (e < 0 || e > 2) continue;

        Registro r;
        r.codigo = campo[0];
        r.fecha = campo[1];
        r.horaPrevista = campo[2];
        r.horaEntrada = campo[3];
        r.horaSalida = campo[4];
        r.estado = (Estado)e;
        v.push_back(r);
    }
}

int cerrarPendientesViejos(vector<Registro>& v) {
    string hoy = fechaActual();
    int cerrados = 0;
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].estado == EN_GIMNASIO && v[i].fecha != hoy) {
            v[i].horaSalida = "23:59";
            v[i].estado = CUMPLIDA;
            cerrados++;
        }
    }
    return cerrados;
}
