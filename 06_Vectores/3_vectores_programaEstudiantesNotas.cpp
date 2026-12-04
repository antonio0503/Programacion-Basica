#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Definir los vectores para almacenar los datos personales
vector<string> nombresEstudiantes(15);
vector<string> numeroCuentaEstudiante(15);
vector<int> edadEstudiante(15);
vector<char> sexoEstudiante(15);
vector<string> carreraEstudiante(15);

// Vectores para almacenar las notas
vector<float> notas1(15);
vector<float> notas2(15);
vector<float> notas3(15);
vector<float> notasFinales(15);

// Vectores para almacenar las observaciones
vector<string> observacion1(15);
vector<string> observacion2(15);
vector<string> observacion3(15);
vector<string> observacionEstudiante(15);

// Contador de estudiantes registrados
int i = 0;

int main()
{
    char respuesta;

    cout << fixed << setprecision(2);

    // Encabezado de bienvenida
    cout << "===== PROGRAMA DE GESTION DE ESTUDIANTES =====" << endl;

    do
    {
        // Entrada de datos personales
        cout << "\n========== ESTUDIANTE " << i + 1 << " ==========" << endl;

        cout << "Ingrese el nombre del estudiante: ";
        getline(cin >> ws, nombresEstudiantes[i]);

        cout << "Ingrese el numero de cuenta: ";
        cin >> numeroCuentaEstudiante[i];

        // Ingresar y validar edad
        cout << "Ingrese la edad del estudiante: ";
        cin >> edadEstudiante[i];

        while (cin.fail() || edadEstudiante[i] <= 0 || edadEstudiante[i] > 100)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Edad fuera de rango o no valida" << endl;
            cout << "Ingrese la edad del estudiante: ";
            cin >> edadEstudiante[i];
        }

        // Ingresar y validar sexo
        cout << "Ingrese el sexo del estudiante (M/F): ";
        cin >> sexoEstudiante[i];

        while (sexoEstudiante[i] != 'M' &&
               sexoEstudiante[i] != 'm' &&
               sexoEstudiante[i] != 'F' &&
               sexoEstudiante[i] != 'f')
        {
            cout << "Sexo no valido" << endl;
            cout << "Ingrese el sexo del estudiante (M/F): ";
            cin >> sexoEstudiante[i];
        }

        // Ingresar carrera
        cout << "Ingrese la carrera del estudiante: ";
        getline(cin >> ws, carreraEstudiante[i]);

        // Ingresar y validar nota del primer parcial
        cout << "Ingrese la nota del I parcial (0-100): ";
        cin >> notas1[i];

        while (cin.fail() || notas1[i] < 0 || notas1[i] > 100)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nota no valida" << endl;
            cout << "Ingrese la nota del I parcial: ";
            cin >> notas1[i];
        }

        // Ingresar y validar nota del segundo parcial
        cout << "Ingrese la nota del II parcial (0-100): ";
        cin >> notas2[i];

        while (cin.fail() || notas2[i] < 0 || notas2[i] > 100)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nota no valida" << endl;
            cout << "Ingrese la nota del II parcial: ";
            cin >> notas2[i];
        }

        // Ingresar y validar nota del tercer parcial
        cout << "Ingrese la nota del III parcial (0-100): ";
        cin >> notas3[i];

        while (cin.fail() || notas3[i] < 0 || notas3[i] > 100)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nota no valida" << endl;
            cout << "Ingrese la nota del III parcial: ";
            cin >> notas3[i];
        }

        // Determinar observacion del primer parcial
        if (notas1[i] >= 65)
        {
            observacion1[i] = "Aprobado";
        }
        else
        {
            observacion1[i] = "Reprobado";
        }

        // Determinar observacion del segundo parcial
        if (notas2[i] >= 65)
        {
            observacion2[i] = "Aprobado";
        }
        else
        {
            observacion2[i] = "Reprobado";
        }

        // Determinar observacion del tercer parcial
        if (notas3[i] >= 65)
        {
            observacion3[i] = "Aprobado";
        }
        else
        {
            observacion3[i] = "Reprobado";
        }

        // Calcular la nota final ponderada
        notasFinales[i] = (notas1[i] * 0.25) +
                          (notas2[i] * 0.35) +
                          (notas3[i] * 0.40);

        // Determinar observacion de la nota final
        if (notasFinales[i] >= 65)
        {
            observacionEstudiante[i] = "Aprobado";
        }
        else
        {
            observacionEstudiante[i] = "Reprobado";
        }

        // Mostrar resultados individuales
        cout << "\n========== RESULTADOS ==========" << endl;

        cout << "Estudiante: " << nombresEstudiantes[i] << endl;

        cout << "I Parcial: " << notas1[i]
             << " - " << observacion1[i] << endl;

        cout << "II Parcial: " << notas2[i]
             << " - " << observacion2[i] << endl;

        cout << "III Parcial: " << notas3[i]
             << " - " << observacion3[i] << endl;

        cout << "Nota final: " << notasFinales[i] << "%" << endl;

        cout << "Observacion final: "
             << observacionEstudiante[i] << endl;

        // Incrementar el contador de estudiantes
        i++;

        // Verificar si se alcanzo el limite de estudiantes
        if (i == 15)
        {
            cout << "\nLimite de estudiantes alcanzado." << endl;
            break;
        }

        // Preguntar si desea registrar otro estudiante
        cout << "\nDesea ingresar otro estudiante? (S/N): ";
        cin >> respuesta;

        while (respuesta != 'S' && respuesta != 's' &&
               respuesta != 'N' && respuesta != 'n')
        {
            cout << "Respuesta no valida. Ingrese S/N: ";
            cin >> respuesta;
        }

    } while (respuesta == 's' || respuesta == 'S');

    // Mostrar reporte de todos los estudiantes registrados
    cout << "\n================ REPORTE FINAL ================" << endl;

    cout << left
         << setw(5) << "No."
         << setw(25) << "Nombre"
         << setw(18) << "Cuenta"
         << setw(10) << "I Parcial"
         << setw(12) << "II Parcial"
         << setw(13) << "III Parcial"
         << setw(12) << "Nota final"
         << setw(15) << "Observacion"
         << endl;

    // Recorrer los vectores de estudiantes registrados
    for (int j = 0; j < i; j++)
    {
        cout << left
             << setw(5) << j + 1
             << setw(25) << nombresEstudiantes[j]
             << setw(18) << numeroCuentaEstudiante[j]
             << setw(10) << notas1[j]
             << setw(12) << notas2[j]
             << setw(13) << notas3[j]
             << setw(12) << notasFinales[j]
             << setw(15) << observacionEstudiante[j]
             << endl;
    }

    cout << "\nTotal de estudiantes registrados: " << i << endl;

    return 0;
}