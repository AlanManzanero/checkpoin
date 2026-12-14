

// checkpoin.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

struct Grupo {
    string nombre;
    string carrera;
};

struct Alumno {
    string nombre;
    string matricula;
    float calif[3];
    int grupo; // 1 a ng
};

struct Maestro {
    string nombre;
    string materia;
};

const string ARCHIVO_DATOS = "datos_sistema.txt";
const string ARCHIVO_REPORTE = "reporte_alumnos_promedio.txt";

// --- FUNCIONES AUXILIARES DE ENTRADA Y FORMATO ---

int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        cout << "Entrada invalida. Ingresa un numero entero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

float leerFlotante(const string& mensaje) {
    float valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        cout << "Entrada invalida. Ingresa un numero valido.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

float leerFlotanteRango(const string& mensaje, float minVal, float maxVal) {
    while (true) {
        float valor = leerFlotante(mensaje);
        if (valor >= minVal && valor <= maxVal) {
            return valor;
        }
        cout << "Valor fuera de rango. Ingresa un numero entre "
            << minVal << " y " << maxVal << ".\n";
    }
}

string aMinusculas(string texto) {
    for (size_t i = 0; i < texto.size(); i++) {
        texto[i] = static_cast<char>(tolower(static_cast<unsigned char>(texto[i])));
    }
    return texto;
}

bool confirmarAccion(const string& mensaje) {
    string resp;
    while (true) {
        cout << mensaje << " (s/n): ";
        getline(cin, resp);
        string lim = aMinusculas(resp);
        if (lim == "s" || lim == "si") return true;
        if (lim == "n" || lim == "no") return false;
        cout << "Responde 's' o 'n'.\n";
    }
}

float calcularPromedio(const Alumno& a) {
    return (a.calif[0] + a.calif[1] + a.calif[2]) / 3.0f;
}

// --- PERSISTENCIA Y REPORTE (PUNTOS 8, 9, 10 Y MANEJO DE ERRORES) ---

void guardarDatos(const Grupo grupos[], int ng,
    const Alumno alumnos[], int na,
    const Maestro maestros[], int nm) {
    ofstream out(ARCHIVO_DATOS.c_str());
    if (!out.is_open()) {
        cout << "Error: no se pudo abrir '" << ARCHIVO_DATOS << "' para guardar.\n";
        return;
    }

    out << ng << "\n";
    for (int i = 0; i < ng; i++) {
        out << grupos[i].nombre << "\n";
        out << grupos[i].carrera << "\n";
    }

    out << na << "\n";
    for (int i = 0; i < na; i++) {
        out << alumnos[i].nombre << "\n";
        out << alumnos[i].matricula << "\n";
        out << alumnos[i].calif[0] << " "
            << alumnos[i].calif[1] << " "
            << alumnos[i].calif[2] << "\n";
        out << alumnos[i].grupo << "\n";
    }

    out << nm << "\n";
    for (int i = 0; i < nm; i++) {
        out << maestros[i].nombre << "\n";
        out << maestros[i].materia << "\n";
    }

    out.flush();
    if (!out.good()) {
        cout << "Error: fallo al escribir los datos en '" << ARCHIVO_DATOS << "'.\n";
        out.close();
        return;
    }

    out.close();
    cout << "Datos guardados correctamente en '" << ARCHIVO_DATOS << "' ("
        << ng << " grupos, " << na << " alumnos, " << nm << " maestros).\n";
}

bool cargarDatos(Grupo grupos[], int& ng,
    Alumno alumnos[], int& na,
    Maestro maestros[], int& nm,
    bool alIniciar) {
    ifstream in(ARCHIVO_DATOS.c_str());
    if (!in.is_open()) {
        ng = 0;
        na = 0;
        nm = 0;
        if (alIniciar) {
            cout << "[Inicio] No existe '" << ARCHIVO_DATOS << "'. Iniciando con datos vacios.\n";
        }
        else {
            cout << "Aviso: no se encontro '" << ARCHIVO_DATOS << "'. Los datos permanecen vacios.\n";
        }
        return false;
    }

    int tempNg = 0, tempNa = 0, tempNm = 0;

    if (!(in >> tempNg)) {
        ng = na = nm = 0;
        cout << "Aviso: '" << ARCHIVO_DATOS << "' esta vacio. Iniciando con datos vacios.\n";
        return false;
    }
    in.ignore(numeric_limits<streamsize>::max(), '\n');

    ng = 0;
    for (int i = 0; i < tempNg; i++) {
        Grupo g;
        if (!getline(in, g.nombre) || !getline(in, g.carrera)) break;
        if (ng < 20) {
            grupos[ng++] = g;
        }
    }

    if (!(in >> tempNa)) {
        na = nm = 0;
        cout << "Datos cargados (" << ng << " grupos, 0 alumnos, 0 maestros).\n";
        return true;
    }
    in.ignore(numeric_limits<streamsize>::max(), '\n');

    na = 0;
    for (int i = 0; i < tempNa; i++) {
        Alumno a;
        if (!getline(in, a.nombre) || !getline(in, a.matricula)) break;
        if (!(in >> a.calif[0] >> a.calif[1] >> a.calif[2] >> a.grupo)) break;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        if (na < 100) {
            alumnos[na++] = a;
        }
    }

    if (!(in >> tempNm)) {
        nm = 0;
        cout << "Datos cargados (" << ng << " grupos, " << na << " alumnos, 0 maestros).\n";
        return true;
    }
    in.ignore(numeric_limits<streamsize>::max(), '\n');

    nm = 0;
    for (int i = 0; i < tempNm; i++) {
        Maestro m;
        if (!getline(in, m.nombre) || !getline(in, m.materia)) break;
        if (nm < 50) {
            maestros[nm++] = m;
        }
    }

    in.close();
    cout << "Datos cargados correctamente ("
        << ng << " grupos, " << na << " alumnos, " << nm << " maestros).\n";
    return true;
}

void generarReportePromedio(const Alumno alumnos[], int na,
    const Grupo grupos[], int ng) {
    ofstream rep(ARCHIVO_REPORTE.c_str());
    if (!rep.is_open()) {
        cout << "Error: no se pudo crear '" << ARCHIVO_REPORTE << "'.\n";
        return;
    }

    rep << "REPORTE DE ALUMNOS ORDENADOS POR PROMEDIO\n";
    rep << "========================================================================\n";

    if (na == 0) {
        rep << "No hay alumnos registrados.\n";
        rep.flush();
        if (!rep.good()) {
            cout << "Error: fallo al escribir el reporte en '" << ARCHIVO_REPORTE << "'.\n";
            rep.close();
            return;
        }
        rep.close();
        cout << "Reporte generado en '" << ARCHIVO_REPORTE << "' (sin alumnos registrados).\n";
        return;
    }

    Alumno ordenados[100];
    for (int i = 0; i < na; i++) {
        ordenados[i] = alumnos[i];
    }

    sort(ordenados, ordenados + na, [](const Alumno& a, const Alumno& b) {
        return calcularPromedio(a) > calcularPromedio(b);
        });

    rep << left << setw(5) << "#"
        << setw(14) << "Matricula"
        << setw(26) << "Nombre"
        << setw(16) << "Grupo"
        << right << setw(11) << "Promedio\n";
    rep << "------------------------------------------------------------------------\n";

    for (int i = 0; i < na; i++) {
        string nombreGrupo = "Sin grupo";
        if (ordenados[i].grupo >= 1 && ordenados[i].grupo <= ng) {
            nombreGrupo = grupos[ordenados[i].grupo - 1].nombre;
        }

        rep << left << setw(5) << (i + 1)
            << setw(14) << ordenados[i].matricula.substr(0, 13)
            << setw(26) << ordenados[i].nombre.substr(0, 25)
            << setw(16) << nombreGrupo.substr(0, 15)
            << right << setw(11) << fixed << setprecision(2) << calcularPromedio(ordenados[i]) << "\n";
    }

    rep.flush();
    if (!rep.good()) {
        cout << "Error: fallo al escribir el reporte en '" << ARCHIVO_REPORTE << "'.\n";
        rep.close();
        return;
    }

    rep.close();
    cout << "Reporte generado correctamente en '" << ARCHIVO_REPORTE << "'.\n";
}

// --- PROGRAMA PRINCIPAL (LOS 11 PUNTOS DEL MENU) ---

int main() {
    Alumno alumnos[100];
    Maestro maestros[50];
    Grupo grupos[20];
    int na = 0, nm = 0, ng = 0, op = 0;

    // Carga automatica al iniciar con manejo de error si no existe archivo
    cargarDatos(grupos, ng, alumnos, na, maestros, nm, true);

    do {
        cout << "\n================ SISTEMA DE ALUMNOS v3 ================";
        cout << "\n1.  Capturar grupos y carreras";
        cout << "\n2.  Capturar alumnos";
        cout << "\n3.  Capturar maestros";
        cout << "\n4.  Promedios de alumnos";
        cout << "\n5.  Mejor alumno por grupo";
        cout << "\n6.  Alumnos por carrera";
        cout << "\n7.  Mostrar maestros";
        cout << "\n8.  Guardar datos en archivo";
        cout << "\n9.  Cargar datos desde archivo";
        cout << "\n10. Generar reporte (alumnos ordenados por promedio)";
        cout << "\n11. Salir";
        cout << "\n=======================================================";
        op = leerEntero("\nOpcion: ");

        // PUNTO 1: Capturar grupos y carreras
        if (op == 1) {
            if (ng >= 20) {
                cout << "Limite maximo de 20 grupos alcanzado.\n";
            }
            else {
                int n = leerEntero("Cantidad de grupos: ");
                for (int i = 0; i < n && ng < 20; i++) {
                    cout << "\n--- Grupo " << (ng + 1) << " ---\n";
                    cout << "Nombre del grupo: ";
                    getline(cin, grupos[ng].nombre);
                    cout << "Carrera: ";
                    getline(cin, grupos[ng].carrera);
                    ng++;
                }
            }
        }
        // PUNTO 2: Capturar alumnos
        else if (op == 2) {
            if (ng == 0) {
                cout << "Registra grupos primero.\n";
            }
            else if (na >= 100) {
                cout << "Limite maximo de 100 alumnos alcanzado.\n";
            }
            else {
                int n = leerEntero("Cantidad de alumnos: ");
                for (int i = 0; i < n && na < 100; i++) {
                    cout << "\n--- Alumno " << (na + 1) << " ---\n";
                    cout << "Nombre: ";
                    getline(cin, alumnos[na].nombre);
                    cout << "Matricula: ";
                    getline(cin, alumnos[na].matricula);

                    for (int j = 0; j < 3; j++) {
                        alumnos[na].calif[j] = leerFlotanteRango(
                            "Calificacion " + to_string(j + 1) + " (0-100): ", 0.0f, 100.0f);
                    }

                    cout << "Grupos disponibles:\n";
                    for (int g = 0; g < ng; g++) {
                        cout << "  " << (g + 1) << ". " << grupos[g].nombre
                            << " (" << grupos[g].carrera << ")\n";
                    }

                    int numGrupo;
                    while (true) {
                        numGrupo = leerEntero("Numero de grupo (1-" + to_string(ng) + "): ");
                        if (numGrupo >= 1 && numGrupo <= ng) {
                            break;
                        }
                        cout << "Numero de grupo fuera de rango. Intenta de nuevo.\n";
                    }
                    alumnos[na].grupo = numGrupo;
                    na++;
                }
            }
        }
        // PUNTO 3: Capturar maestros
        else if (op == 3) {
            if (nm >= 50) {
                cout << "Limite maximo de 50 maestros alcanzado.\n";
            }
            else {
                int n = leerEntero("Cantidad de maestros: ");
                for (int i = 0; i < n && nm < 50; i++) {
                    cout << "\n--- Maestro " << (nm + 1) << " ---\n";
                    cout << "Nombre: ";
                    getline(cin, maestros[nm].nombre);
                    cout << "Materia: ";
                    getline(cin, maestros[nm].materia);
                    nm++;
                }
            }
        }
        // PUNTO 4: Promedios de alumnos
        else if (op == 4) {
            if (na == 0) {
                cout << "No hay alumnos registrados.\n";
            }
            else {
                cout << fixed << setprecision(2);
                for (int i = 0; i < na; i++) {
                    cout << alumnos[i].nombre << " (" << alumnos[i].matricula
                        << ") -> Promedio: " << calcularPromedio(alumnos[i]) << "\n";
                }
            }
        }
        // PUNTO 5: Mejor alumno por grupo
        else if (op == 5) {
            if (ng == 0) {
                cout << "No hay grupos registrados.\n";
            }
            else {
                cout << fixed << setprecision(2);
                for (int g = 1; g <= ng; g++) {
                    int mejor = -1;
                    for (int i = 0; i < na; i++) {
                        if (alumnos[i].grupo == g) {
                            if (mejor == -1 || calcularPromedio(alumnos[i]) > calcularPromedio(alumnos[mejor])) {
                                mejor = i;
                            }
                        }
                    }
                    cout << "Grupo " << grupos[g - 1].nombre << ": ";
                    if (mejor != -1) {
                        cout << alumnos[mejor].nombre
                            << " (Promedio: " << calcularPromedio(alumnos[mejor]) << ")\n";
                    }
                    else {
                        cout << "Sin alumnos\n";
                    }
                }
            }
        }
        // PUNTO 6: Alumnos por carrera
        else if (op == 6) {
            if (na == 0 || ng == 0) {
                cout << "No hay suficientes grupos o alumnos registrados.\n";
            }
            else {
                string carreraBuscada;
                cout << "Carrera a consultar: ";
                getline(cin, carreraBuscada);

                string objetivo = aMinusculas(carreraBuscada);
                int encontrados = 0;

                cout << fixed << setprecision(2);
                for (int i = 0; i < na; i++) {
                    int idxGrupo = alumnos[i].grupo - 1;
                    if (idxGrupo >= 0 && idxGrupo < ng &&
                        aMinusculas(grupos[idxGrupo].carrera) == objetivo) {
                        cout << "- " << alumnos[i].nombre
                            << " | Matricula: " << alumnos[i].matricula
                            << " | Grupo: " << grupos[idxGrupo].nombre
                            << " | Promedio: " << calcularPromedio(alumnos[i]) << "\n";
                        encontrados++;
                    }
                }

                if (encontrados == 0) {
                    cout << "No se encontraron alumnos en la carrera '" << carreraBuscada << "'.\n";
                }
            }
        }
        // PUNTO 7: Mostrar maestros
        else if (op == 7) {
            if (nm == 0) {
                cout << "No hay maestros registrados.\n";
            }
            else {
                for (int i = 0; i < nm; i++) {
                    cout << (i + 1) << ". " << maestros[i].nombre
                        << " - Materia: " << maestros[i].materia << "\n";
                }
            }
        }
        // PUNTO 8: Guardar datos en archivo
        else if (op == 8) {
            guardarDatos(grupos, ng, alumnos, na, maestros, nm);
        }
        // PUNTO 9: Cargar datos desde archivo
        else if (op == 9) {
            if (ng > 0 || na > 0 || nm > 0) {
                if (!confirmarAccion("Ya hay datos en memoria. Cargar sobrescribira los cambios no guardados. Continuar?")) {
                    cout << "Carga cancelada.\n";
                    continue;
                }
            }
            cargarDatos(grupos, ng, alumnos, na, maestros, nm, false);
        }
        // PUNTO 10: Generar reporte ordenado por promedio
        else if (op == 10) {
            generarReportePromedio(alumnos, na, grupos, ng);
        }
        // PUNTO 11: Salir
        else if (op == 11) {
            cout << "Saliendo del sistema...\n";
        }
        else {
            cout << "Opcion no valida. Elige un numero entre 1 y 11.\n";
        }

    } while (op != 11);

    return 0;
}