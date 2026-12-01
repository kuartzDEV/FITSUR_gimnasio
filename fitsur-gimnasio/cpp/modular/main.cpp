/* main.cpp - RESPONSABLE 2
   Dos formas de usar el programa:
     1) Sin argumentos:  gimnasio.exe            -> menu interactivo
     2) Con argumentos:  gimnasio.exe entrada SOC001   -> responde UNA linea de JSON
   La segunda es la que usara el "puente" (Python) de la app.        */
#include "aforo.h"
#include <iostream>
using namespace std;

/* ---------- Modo comandos ---------- */

int ejecutarComando(int argc, char* argv[], vector<Registro>& v) {
    string cmd = argv[1];
    Resultado r;
    r.ok = false;
    r.mensaje = "Uso: entrada COD | salida COD | programar COD FECHA HORA | "
                "cumplida COD FECHA ENTRADA SALIDA | aforo | tabla [FECHA]";

    if (cmd == "entrada" && argc == 3) r = registrarEntrada(v, argv[2]);
    else if (cmd == "salida" && argc == 3) r = registrarSalida(v, argv[2]);
    else if (cmd == "programar" && argc == 5) r = programarAsistencia(v, argv[2], argv[3], argv[4]);
    else if (cmd == "cumplida" && argc == 6) r = marcarCumplida(v, argv[2], argv[3], argv[4], argv[5]);
    else if (cmd == "aforo" && argc == 2) {
        cout << jsonAforo(v) << endl;
        return 0;
    }
    else if (cmd == "tabla" && (argc == 2 || argc == 3)) {
        string fecha = (argc == 3) ? string(argv[2]) : fechaActual();
        if (validarFecha(fecha)) {
            cout << jsonTabla(v, fecha) << endl;
            return 0;
        }
        r.mensaje = "Fecha invalida (use AAAA-MM-DD).";
    }

    cout << jsonResultado(r) << endl;
    return r.ok ? 0 : 1;
}

/* ---------- Menu interactivo ---------- */

string leerLinea(const string& mensaje) {
    cout << mensaje;
    string s;
    getline(cin, s);
    return recortar(s);
}

void mostrarResultado(const Resultado& r) {
    cout << "-> " << r.mensaje << "\n";
}

void menu(vector<Registro>& v) {
    string op;
    do {
        cout << "\n=========== AFORO VIRTUAL ===========\n";
        cout << "Fecha y hora: " << fechaActual() << " " << horaActual() << "\n";
        mostrarAforo(v);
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

        if (op == "1") {
            mostrarResultado(registrarEntrada(v, leerLinea("Codigo de socio: ")));
        } else if (op == "2") {
            mostrarResultado(registrarSalida(v, leerLinea("Codigo de socio: ")));
        } else if (op == "3") {
            string cod = leerLinea("Codigo de socio: ");
            string fecha = leerLinea("Fecha a asistir (AAAA-MM-DD): ");
            string hora = leerLinea("Hora prevista (HH:MM, 24h): ");
            mostrarResultado(programarAsistencia(v, cod, fecha, hora));
        } else if (op == "4") {
            string cod = leerLinea("Codigo de socio: ");
            string fecha = leerLinea("Fecha de la visita (Enter = hoy): ");
            string ent = leerLinea("Hora real de entrada (HH:MM): ");
            string sal = leerLinea("Hora real de salida  (HH:MM): ");
            mostrarResultado(marcarCumplida(v, cod, fecha, ent, sal));
        } else if (op == "5") {
            string fecha = leerLinea("Fecha (Enter = hoy): ");
            if (fecha.empty()) fecha = fechaActual();
            if (validarFecha(fecha)) mostrarTabla(v, fecha);
            else cout << "-> Fecha invalida.\n";
        } else if (op == "6") {
            mostrarAforo(v);
        } else if (op != "0") {
            cout << "-> Opcion no valida.\n";
        }
    } while (op != "0");
    cout << "Hasta luego.\n";
}

/* ---------- Programa principal ---------- */

int main(int argc, char* argv[]) {
    vector<Registro> registros;
    cargar(registros);

    int cerrados = cerrarPendientesViejos(registros);
    if (cerrados > 0) guardar(registros);

    if (argc > 1) return ejecutarComando(argc, argv, registros);  // modo comandos: solo JSON

    if (cerrados > 0)
        cout << "Aviso: se cerraron " << cerrados << " visita(s) de dias anteriores sin salida.\n";
    menu(registros);
    return 0;
}
