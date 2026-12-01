/* =====================================================================
   aforo.h - CONTRATO ENTRE LOS DOS RESPONSABLES
   Aqui se declara TODO lo que los archivos .cpp se prestan entre si.
   Si cambian una funcion aqui, avisen al otro responsable.
   ===================================================================== */
#ifndef AFORO_H
#define AFORO_H

#include <string>
#include <vector>

/* ---------- Constantes ---------- */
const int AFORO_MAXIMO = 30;                   // capacidad del gimnasio
const char* const ARCHIVO = "asistencias.csv"; // archivo de datos
const std::string SIN_HORA = "--:--";          // "aun no hay hora"

/* ---------- Tipos de datos ---------- */
enum Estado { PROGRAMADA = 0, EN_GIMNASIO = 1, CUMPLIDA = 2 };

struct Registro {
    std::string codigo;        // codigo de socio
    std::string fecha;         // AAAA-MM-DD
    std::string horaPrevista;  // HH:MM si fue programada, o --:--
    std::string horaEntrada;   // HH:MM real, o --:--
    std::string horaSalida;    // HH:MM real, o --:--
    Estado estado;
};

// Lo que devuelve cada operacion: si salio bien y un mensaje para mostrar.
struct Resultado {
    bool ok;
    std::string mensaje;
};

/* =====================================================================
   RESPONSABLE 1  ->  datos.cpp
   ===================================================================== */
std::string fechaActual();                      // "AAAA-MM-DD" de hoy
std::string horaActual();                       // "HH:MM" de ahora
std::string recortar(const std::string& s);     // quita espacios de los extremos
bool validarFecha(const std::string& f);        // AAAA-MM-DD, con meses y bisiestos
bool validarHora(const std::string& h);         // HH:MM en formato 24 horas
bool validarCodigo(std::string& c);             // 3 a 10 letras/numeros; lo pasa a MAYUSCULAS

int contarAdentro(const std::vector<Registro>& v);                      // personas EN_GIMNASIO
int buscarAdentro(const std::vector<Registro>& v, const std::string& codigo);   // posicion o -1
int buscarProgramada(const std::vector<Registro>& v, const std::string& codigo,
                     const std::string& fecha);                         // posicion o -1
int contarReservasHora(const std::vector<Registro>& v, const std::string& fecha,
                       const std::string& hora);                        // visitas en esa hora

bool guardar(const std::vector<Registro>& v);   // escribe el CSV; false si falla
void cargar(std::vector<Registro>& v);          // lee el CSV (si existe)
int cerrarPendientesViejos(std::vector<Registro>& v);   // cierra visitas olvidadas de dias pasados

/* =====================================================================
   RESPONSABLE 1  ->  salida.cpp
   ===================================================================== */
std::string nivelAforo(int n);                  // BAJO, MEDIO, CASI LLENO o LLENO
std::string nombreEstado(Estado e);             // texto de un estado
void mostrarAforo(const std::vector<Registro>& v);                      // barra en pantalla
void mostrarTabla(const std::vector<Registro>& v, const std::string& fecha);

std::string jsonResultado(const Resultado& r);  // {"ok":true,"mensaje":"..."}
std::string jsonAforo(const std::vector<Registro>& v);
std::string jsonTabla(const std::vector<Registro>& v, const std::string& fecha);

/* =====================================================================
   RESPONSABLE 2  ->  operaciones.cpp
   Ninguna imprime nada: devuelven un Resultado y quien las llama decide
   si lo muestra en pantalla (menu) o como JSON (modo comandos).
   ===================================================================== */
Resultado registrarEntrada(std::vector<Registro>& v, const std::string& codigo);
Resultado registrarSalida(std::vector<Registro>& v, const std::string& codigo);
Resultado programarAsistencia(std::vector<Registro>& v, const std::string& codigo,
                              const std::string& fecha, const std::string& hora);
Resultado marcarCumplida(std::vector<Registro>& v, const std::string& codigo,
                         const std::string& fecha, const std::string& horaEntrada,
                         const std::string& horaSalida);

#endif
