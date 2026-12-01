/* =====================================================================
   AFORO VIRTUAL - Modulo en C++ para la app del gimnasio
   ---------------------------------------------------------------------
   Funciones:
     1. Registrar entrada de un socio (hora real del sistema)
     2. Registrar salida (cierra la visita como CUMPLIDA)
     3. Programar asistencia para un dia y una hora
     4. Marcar una asistencia programada como cumplida (correccion manual)
     5. Ver la tabla de asistencias de un dia
     6. Ver el aforo actual (personas dentro / aforo maximo)

   Los datos se guardan en "asistencias.csv" (separado por ';'),
   para que luego Python / MySQL puedan leerlos.

   Compatible con Dev-C++ (C++11). Sin tildes para evitar problemas
   de codificacion en la consola de Windows.
   ===================================================================== */

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <cctype>
using namespace std;

/* ---------- Constantes ---------- */
const int AFORO_MAXIMO = 30;               // capacidad del gimnasio
const char* ARCHIVO = "asistencias.csv";   // archivo de datos
const string SIN_HORA = "--:--";           // marca de "aun no hay hora"

/* ---------- Tipos de datos ---------- */
enum Estado { PROGRAMADA = 0, EN_GIMNASIO = 1, CUMPLIDA = 2 };

struct Registro {
    string codigo;        // codigo de socio
    string fecha;         // AAAA-MM-DD
    string horaPrevista;  // HH:MM (si fue programada) o --:--
    string horaEntrada;   // HH:MM real o --:--
    string horaSalida;    // HH:MM real o --:--
    Estado estado;
};

/* =====================================================================
   BLOQUE 1: utilidades de tiempo y validacion
   ===================================================================== */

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

string recortar(const string& s) {   // quita espacios al inicio y al final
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

// Codigo valido: 3 a 10 caracteres, solo letras y numeros. Lo pasa a mayusculas.
// (Ajustar a la regla real de los codigos de socio del gimnasio.)
bool validarCodigo(string& c) {
    c = recortar(c);
    if (c.size() < 3 || c.size() > 10) return false;
    for (size_t i = 0; i < c.size(); i++) {
        if (!isalnum((unsigned char)c[i])) return false;
        c[i] = (char)toupper((unsigned char)c[i]);
    }
    return true;
}

/* =====================================================================
   BLOQUE 2: entrada de datos
   ===================================================================== */

string leerLinea(const string& mensaje) {
    cout << mensaje;
    string s;
    getline(cin, s);
    return recortar(s);
}

// Devuelve el codigo valido, o "" si es invalido.
string pedirCodigo() {
    string c = leerLinea("Codigo de socio: ");
    if (!validarCodigo(c)) {
        cout << "-> Codigo invalido (3 a 10 letras/numeros).\n";
        return "";
    }
    return c;
}

/* =====================================================================
   BLOQUE 3: consultas sobre el vector de registros
   ===================================================================== */

int contarAdentro(const vector<Registro>& v) {
    int n = 0;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].estado == EN_GIMNASIO) n++;
    return n;
}

// Posicion del socio si esta dentro ahora mismo; -1 si no.
int buscarAdentro(const vector<Registro>& v, const string& codigo) {
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].estado == EN_GIMNASIO && v[i].codigo == codigo) return (int)i;
    return -1;
}

// Posicion de una asistencia PROGRAMADA (pendiente) de ese socio en esa fecha.
int buscarProgramada(const vector<Registro>& v, const string& codigo, const string& fecha) {
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].estado == PROGRAMADA && v[i].codigo == codigo && v[i].fecha == fecha)
            return (int)i;
    return -1;
}

// Cuantas visitas hay programadas en la misma hora (HH) de una fecha.
int contarReservasHora(const vector<Registro>& v, const string& fecha, const string& hora) {
    int n = 0;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].fecha == fecha && v[i].horaPrevista != SIN_HORA &&
            v[i].horaPrevista.substr(0, 2) == hora.substr(0, 2)) n++;
    return n;
}

/* =====================================================================
   BLOQUE 4: archivo CSV
   ===================================================================== */

void guardar(const vector<Registro>& v) {
    ofstream out(ARCHIVO);
    if (!out) {
        cout << "ADVERTENCIA: no se pudo guardar en " << ARCHIVO << "\n";
        return;
    }
    for (size_t i = 0; i < v.size(); i++) {
        out << v[i].codigo << ';' << v[i].fecha << ';' << v[i].horaPrevista << ';'
            << v[i].horaEntrada << ';' << v[i].horaSalida << ';' << (int)v[i].estado << '\n';
    }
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

// Si alguien quedo "dentro" de un dia anterior (olvido marcar salida),
// se cierra su visita para que no infle el aforo para siempre.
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

/* =====================================================================
   BLOQUE 5: aforo y tabla
   ===================================================================== */

string nivelAforo(int n) {
    int pct = n * 100 / AFORO_MAXIMO;
    if (n >= AFORO_MAXIMO) return "LLENO";
    if (pct >= 85) return "CASI LLENO";
    if (pct >= 50) return "MEDIO";
    return "BAJO";
}

void mostrarAforo(const vector<Registro>& v) {
    int n = contarAdentro(v);
    int pct = n * 100 / AFORO_MAXIMO;
    int llenos = n * 20 / AFORO_MAXIMO;    // barra de 20 casillas
    cout << "AFORO: [";
    for (int i = 0; i < 20; i++) cout << (i < llenos ? '#' : '.');
    cout << "] " << n << "/" << AFORO_MAXIMO << " (" << pct << "%) - " << nivelAforo(n) << "\n";
}

string nombreEstado(Estado e) {
    if (e == PROGRAMADA) return "PROGRAMADA";
    if (e == EN_GIMNASIO) return "EN GIMNASIO";
    return "CUMPLIDA";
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

/* =====================================================================
   BLOQUE 6: operaciones del menu
   ===================================================================== */

void registrarEntrada(vector<Registro>& v) {
    string codigo = pedirCodigo();
    if (codigo.empty()) return;

    if (buscarAdentro(v, codigo) != -1) {
        cout << "-> El socio " << codigo << " ya esta dentro del gimnasio.\n";
        return;
    }
    if (contarAdentro(v) >= AFORO_MAXIMO) {
        cout << "-> Aforo completo (" << AFORO_MAXIMO << "). Espere a que alguien salga.\n";
        return;
    }

    string hoy = fechaActual(), ahora = horaActual();
    int p = buscarProgramada(v, codigo, hoy);
    if (p != -1) {                         // tenia una visita programada para hoy
        v[p].horaEntrada = ahora;
        v[p].estado = EN_GIMNASIO;
    } else {                               // visita espontanea
        Registro r = {codigo, hoy, SIN_HORA, ahora, SIN_HORA, EN_GIMNASIO};
        v.push_back(r);
    }
    guardar(v);
    cout << "-> Entrada registrada: " << codigo << " a las " << ahora << ".\n";
}

void registrarSalida(vector<Registro>& v) {
    string codigo = pedirCodigo();
    if (codigo.empty()) return;

    int i = buscarAdentro(v, codigo);
    if (i == -1) {
        cout << "-> El socio " << codigo << " no tiene una entrada abierta.\n";
        return;
    }
    v[i].horaSalida = horaActual();
    v[i].estado = CUMPLIDA;
    guardar(v);
    cout << "-> Salida registrada: " << codigo << " a las " << v[i].horaSalida
         << ". Asistencia CUMPLIDA.\n";
}

void programarAsistencia(vector<Registro>& v) {
    string codigo = pedirCodigo();
    if (codigo.empty()) return;

    string hoy = fechaActual();
    string fecha = leerLinea("Fecha a asistir (AAAA-MM-DD): ");
    if (!validarFecha(fecha)) { cout << "-> Fecha invalida.\n"; return; }
    if (fecha < hoy) { cout << "-> No se puede programar en una fecha pasada.\n"; return; }

    string hora = leerLinea("Hora prevista (HH:MM, formato 24h): ");
    if (!validarHora(hora)) { cout << "-> Hora invalida.\n"; return; }
    if (fecha == hoy && hora < horaActual()) {
        cout << "-> Esa hora ya paso.\n";
        return;
    }
    if (buscarProgramada(v, codigo, fecha) != -1) {
        cout << "-> El socio ya tiene una asistencia programada para esa fecha.\n";
        return;
    }
    if (contarReservasHora(v, fecha, hora) >= AFORO_MAXIMO) {
        cout << "-> Esa franja horaria ya no tiene cupos.\n";
        return;
    }

    Registro r = {codigo, fecha, hora, SIN_HORA, SIN_HORA, PROGRAMADA};
    v.push_back(r);
    guardar(v);
    cout << "-> Asistencia programada: " << codigo << " el " << fecha << " a las " << hora << ".\n";
}

// Para visitas programadas que se hicieron pero no se marcaron en el momento.
void marcarCumplida(vector<Registro>& v) {
    string codigo = pedirCodigo();
    if (codigo.empty()) return;

    string hoy = fechaActual();
    string fecha = leerLinea("Fecha de la visita (Enter = hoy): ");
    if (fecha.empty()) fecha = hoy;
    if (!validarFecha(fecha)) { cout << "-> Fecha invalida.\n"; return; }
    if (fecha > hoy) { cout << "-> No se puede marcar cumplida una fecha futura.\n"; return; }

    int i = buscarProgramada(v, codigo, fecha);
    if (i == -1) {
        cout << "-> El socio no tiene una asistencia programada pendiente en esa fecha.\n";
        return;
    }
    string ent = leerLinea("Hora real de entrada (HH:MM): ");
    string sal = leerLinea("Hora real de salida  (HH:MM): ");
    if (!validarHora(ent) || !validarHora(sal)) { cout << "-> Hora invalida.\n"; return; }
    if (sal < ent) { cout << "-> La salida no puede ser antes que la entrada.\n"; return; }

    v[i].horaEntrada = ent;
    v[i].horaSalida = sal;
    v[i].estado = CUMPLIDA;
    guardar(v);
    cout << "-> Asistencia marcada como CUMPLIDA.\n";
}

void verTabla(const vector<Registro>& v) {
    string fecha = leerLinea("Fecha (Enter = hoy): ");
    if (fecha.empty()) fecha = fechaActual();
    if (!validarFecha(fecha)) { cout << "-> Fecha invalida.\n"; return; }
    mostrarTabla(v, fecha);
}

/* =====================================================================
   PROGRAMA PRINCIPAL
   ===================================================================== */

int main() {
    vector<Registro> registros;
    cargar(registros);

    int cerrados = cerrarPendientesViejos(registros);
    if (cerrados > 0) {
        guardar(registros);
        cout << "Aviso: se cerraron " << cerrados << " visita(s) de dias anteriores sin salida.\n";
    }

    string op;
    do {
        cout << "\n=========== AFORO VIRTUAL ===========\n";
        cout << "Fecha y hora: " << fechaActual() << " " << horaActual() << "\n";
        mostrarAforo(registros);
        cout << "-------------------------------------\n";
        cout << "1. Registrar entrada\n";
        cout << "2. Registrar salida\n";
        cout << "3. Programar asistencia\n";
        cout << "4. Marcar asistencia programada como cumplida\n";
        cout << "5. Ver tabla de asistencias\n";
        cout << "6. Ver aforo actual\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        if (!getline(cin, op)) break;      // fin de la entrada
        op = recortar(op);

        if (op == "1") registrarEntrada(registros);
        else if (op == "2") registrarSalida(registros);
        else if (op == "3") programarAsistencia(registros);
        else if (op == "4") marcarCumplida(registros);
        else if (op == "5") verTabla(registros);
        else if (op == "6") mostrarAforo(registros);
        else if (op != "0") cout << "-> Opcion no valida.\n";
    } while (op != "0");

    cout << "Hasta luego.\n";
    return 0;
}
