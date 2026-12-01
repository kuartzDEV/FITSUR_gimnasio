/* salida.cpp - RESPONSABLE 1
   Como se muestra la informacion: en pantalla y en JSON. */
#include "aforo.h"
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

string nivelAforo(int n) {
    int pct = n * 100 / AFORO_MAXIMO;
    if (n >= AFORO_MAXIMO) return "LLENO";
    if (pct >= 85) return "CASI LLENO";
    if (pct >= 50) return "MEDIO";
    return "BAJO";
}

string nombreEstado(Estado e) {
    if (e == PROGRAMADA) return "PROGRAMADA";
    if (e == EN_GIMNASIO) return "EN GIMNASIO";
    return "CUMPLIDA";
}

/* ---------- En pantalla ---------- */

void mostrarAforo(const vector<Registro>& v) {
    int n = contarAdentro(v);
    int pct = n * 100 / AFORO_MAXIMO;
    int llenos = n * 20 / AFORO_MAXIMO;    // barra de 20 casillas
    cout << "AFORO: [";
    for (int i = 0; i < 20; i++) cout << (i < llenos ? '#' : '.');
    cout << "] " << n << "/" << AFORO_MAXIMO << " (" << pct << "%) - " << nivelAforo(n) << "\n";
}

void mostrarTabla(const vector<Registro>& v, const string& fecha) {
    cout << "\nASISTENCIAS DEL " << fecha << "\n";
    cout << left << setw(11) << "CODIGO" << setw(10) << "PREVISTA" << setw(9) << "ENTRADA"
         << setw(9) << "SALIDA" << "ESTADO\n";
    cout << string(50, '-') << "\n";
    int filas = 0;
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].fecha != fecha) continue;
        cout << left << setw(11) << v[i].codigo << setw(10) << v[i].horaPrevista
             << setw(9) << v[i].horaEntrada << setw(9) << v[i].horaSalida
             << nombreEstado(v[i].estado) << "\n";
        filas++;
    }
    if (filas == 0) cout << "(sin registros para esta fecha)\n";
}

/* ---------- En JSON (para que la app lo lea) ---------- */

// Antes de meter un texto entre comillas en JSON, hay que "escapar" \ y "
static string escapar(const string& s) {
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '"' || s[i] == '\\') r += '\\';
        r += s[i];
    }
    return r;
}

string jsonResultado(const Resultado& r) {
    string s = "{\"ok\":";
    s += (r.ok ? "true" : "false");
    s += ",\"mensaje\":\"" + escapar(r.mensaje) + "\"}";
    return s;
}

string jsonAforo(const vector<Registro>& v) {
    int n = contarAdentro(v);
    ostringstream o;
    o << "{\"actual\":" << n << ",\"maximo\":" << AFORO_MAXIMO
      << ",\"porcentaje\":" << (n * 100 / AFORO_MAXIMO)
      << ",\"nivel\":\"" << nivelAforo(n) << "\"}";
    return o.str();
}

string jsonTabla(const vector<Registro>& v, const string& fecha) {
    string s = "{\"fecha\":\"" + fecha + "\",\"registros\":[";
    bool primero = true;
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].fecha != fecha) continue;
        if (!primero) s += ",";
        primero = false;
        s += "{\"codigo\":\"" + escapar(v[i].codigo) + "\"";
        s += ",\"horaPrevista\":\"" + v[i].horaPrevista + "\"";
        s += ",\"horaEntrada\":\"" + v[i].horaEntrada + "\"";
        s += ",\"horaSalida\":\"" + v[i].horaSalida + "\"";
        s += ",\"estado\":\"" + nombreEstado(v[i].estado) + "\"}";
    }
    s += "]}";
    return s;
}
