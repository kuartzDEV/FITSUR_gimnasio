/* operaciones.cpp - RESPONSABLE 2
   Las reglas del gimnasio. Ninguna funcion imprime: devuelven un Resultado. */
#include "aforo.h"
using namespace std;

static Resultado hacer(bool ok, const string& mensaje) {
    Resultado r;
    r.ok = ok;
    r.mensaje = mensaje;
    return r;
}

Resultado registrarEntrada(vector<Registro>& v, const string& codigoCrudo) {
    string codigo = codigoCrudo;
    if (!validarCodigo(codigo))
        return hacer(false, "Codigo invalido (3 a 10 letras o numeros).");

    if (buscarAdentro(v, codigo) != -1)
        return hacer(false, "El socio " + codigo + " ya esta dentro del gimnasio.");

    if (contarAdentro(v) >= AFORO_MAXIMO)
        return hacer(false, "Aforo completo. Espere a que alguien salga.");

    string hoy = fechaActual(), ahora = horaActual();
    int p = buscarProgramada(v, codigo, hoy);
    if (p != -1) {                         // tenia una visita programada para hoy
        v[p].horaEntrada = ahora;
        v[p].estado = EN_GIMNASIO;
    } else {                               // visita espontanea
        Registro r = {codigo, hoy, SIN_HORA, ahora, SIN_HORA, EN_GIMNASIO};
        v.push_back(r);
    }
    if (!guardar(v)) return hacer(false, "No se pudo guardar el archivo.");
    return hacer(true, "Entrada registrada: " + codigo + " a las " + ahora + ".");
}

Resultado registrarSalida(vector<Registro>& v, const string& codigoCrudo) {
    string codigo = codigoCrudo;
    if (!validarCodigo(codigo))
        return hacer(false, "Codigo invalido (3 a 10 letras o numeros).");

    int i = buscarAdentro(v, codigo);
    if (i == -1)
        return hacer(false, "El socio " + codigo + " no tiene una entrada abierta.");

    v[i].horaSalida = horaActual();
    v[i].estado = CUMPLIDA;
    if (!guardar(v)) return hacer(false, "No se pudo guardar el archivo.");
    return hacer(true, "Salida registrada: " + codigo + " a las " + v[i].horaSalida +
                       ". Asistencia CUMPLIDA.");
}

Resultado programarAsistencia(vector<Registro>& v, const string& codigoCrudo,
                              const string& fecha, const string& hora) {
    string codigo = codigoCrudo;
    if (!validarCodigo(codigo))
        return hacer(false, "Codigo invalido (3 a 10 letras o numeros).");
    if (!validarFecha(fecha)) return hacer(false, "Fecha invalida (use AAAA-MM-DD).");
    if (!validarHora(hora)) return hacer(false, "Hora invalida (use HH:MM, 24 horas).");

    string hoy = fechaActual();
    if (fecha < hoy) return hacer(false, "No se puede programar en una fecha pasada.");
    if (fecha == hoy && hora < horaActual()) return hacer(false, "Esa hora ya paso.");

    if (buscarProgramada(v, codigo, fecha) != -1)
        return hacer(false, "El socio ya tiene una asistencia programada para esa fecha.");
    if (contarReservasHora(v, fecha, hora) >= AFORO_MAXIMO)
        return hacer(false, "Esa franja horaria ya no tiene cupos.");

    Registro r = {codigo, fecha, hora, SIN_HORA, SIN_HORA, PROGRAMADA};
    v.push_back(r);
    if (!guardar(v)) return hacer(false, "No se pudo guardar el archivo.");
    return hacer(true, "Asistencia programada: " + codigo + " el " + fecha + " a las " + hora + ".");
}

Resultado marcarCumplida(vector<Registro>& v, const string& codigoCrudo,
                         const string& fechaCruda, const string& horaEntrada,
                         const string& horaSalida) {
    string codigo = codigoCrudo;
    if (!validarCodigo(codigo))
        return hacer(false, "Codigo invalido (3 a 10 letras o numeros).");

    string hoy = fechaActual();
    string fecha = fechaCruda.empty() ? hoy : fechaCruda;   // vacio = hoy
    if (!validarFecha(fecha)) return hacer(false, "Fecha invalida (use AAAA-MM-DD).");
    if (fecha > hoy) return hacer(false, "No se puede marcar cumplida una fecha futura.");

    int i = buscarProgramada(v, codigo, fecha);
    if (i == -1)
        return hacer(false, "El socio no tiene una asistencia programada pendiente en esa fecha.");

    if (!validarHora(horaEntrada) || !validarHora(horaSalida))
        return hacer(false, "Hora invalida (use HH:MM, 24 horas).");
    if (horaSalida < horaEntrada)
        return hacer(false, "La salida no puede ser antes que la entrada.");

    v[i].horaEntrada = horaEntrada;
    v[i].horaSalida = horaSalida;
    v[i].estado = CUMPLIDA;
    if (!guardar(v)) return hacer(false, "No se pudo guardar el archivo.");
    return hacer(true, "Asistencia marcada como CUMPLIDA.");
}
