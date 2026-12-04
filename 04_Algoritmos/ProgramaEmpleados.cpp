#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Definir variables del empleado
string nombreEmpleado, cargoEmpleado;
int edadEmpleado, tipoEmpleado;
char sexoEmpleado;

// Definir variables para las horas
double horasDiariasLV, horasSabado;
double horasSemanalesLV, horasSemanalesLS;
double horasMensuales;

// Definir variables para los sueldos
double salarioEmpleado, sueldoHora;
double sueldoMinuto, sueldoSegundo;
double sueldoDiarioLV, sueldoSabado;
double sueldoSemanalLV, sueldoSemanalLS;
double sueldoQuincenal;

int main()
{
    cout << "========== PILLOFON ==========" << endl;

    // Ingresar nombre del empleado
    cout << "Ingrese el nombre del empleado: ";
    getline(cin >> ws, nombreEmpleado);

    // Ingresar y validar edad
    cout << "Ingrese la edad del empleado: ";
    cin >> edadEmpleado;

    while (edadEmpleado < 18 || edadEmpleado > 65)
    {
        cout << "Edad fuera de rango" << endl;
        cout << "Ingrese la edad del empleado: ";
        cin >> edadEmpleado;
    }

    // Ingresar y validar sexo
    cout << "Ingrese el sexo del empleado (M/F): ";
    cin >> sexoEmpleado;

    while (sexoEmpleado != 'M' && sexoEmpleado != 'm' &&
           sexoEmpleado != 'F' && sexoEmpleado != 'f')
    {
        cout << "Sexo no valido" << endl;
        cout << "Ingrese el sexo del empleado: ";
        cin >> sexoEmpleado;
    }

    // Ingresar y validar salario mensual
    cout << "Ingrese el salario mensual del empleado: ";
    cin >> salarioEmpleado;

    while (salarioEmpleado <= 16000)
    {
        cout << "Salario no valido" << endl;
        cout << "Ingrese el salario del empleado: ";
        cin >> salarioEmpleado;
    }

    // Seleccionar tipo de empleado
    cout << "\n===== TIPO DE EMPLEADO =====" << endl;
    cout << "1. Empleado de planta" << endl;
    cout << "2. Empleado de medio tiempo" << endl;
    cout << "3. Empleado por contrato" << endl;
    cout << "Ingrese una opcion: ";
    cin >> tipoEmpleado;

    // Validar tipo de empleado
    while (tipoEmpleado < 1 || tipoEmpleado > 3)
    {
        cout << "Tipo de empleado no valido" << endl;
        cout << "Ingrese una opcion: ";
        cin >> tipoEmpleado;
    }

    // Asignar horas segun el tipo de empleado
    switch (tipoEmpleado)
    {
        case 1:
            cargoEmpleado = "Empleado de planta";
            horasDiariasLV = 9.5;
            horasSabado = 6;
            break;

        case 2:
            cargoEmpleado = "Empleado de medio tiempo";
            horasDiariasLV = 4;
            horasSabado = 0;
            break;

        case 3:
            cargoEmpleado = "Empleado por contrato";

            cout << "Ingrese las horas diarias de lunes a viernes: ";
            cin >> horasDiariasLV;

            while (horasDiariasLV <= 0 || horasDiariasLV > 24)
            {
                cout << "Cantidad de horas no valida: ";
                cin >> horasDiariasLV;
            }

            cout << "Ingrese las horas trabajadas el sabado: ";
            cin >> horasSabado;

            while (horasSabado < 0 || horasSabado > 24)
            {
                cout << "Cantidad de horas no valida: ";
                cin >> horasSabado;
            }
            break;
    }

    // Calcular horas de trabajo
    horasSemanalesLV = horasDiariasLV * 5;
    horasSemanalesLS = horasSemanalesLV + horasSabado;
    horasMensuales = horasSemanalesLS * 4;

    // Calcular sueldo por hora
    sueldoHora = salarioEmpleado / horasMensuales;

    // Calcular sueldo por minuto y segundo
    sueldoMinuto = sueldoHora / 60;
    sueldoSegundo = sueldoMinuto / 60;

    // Calcular sueldos diarios
    sueldoDiarioLV = sueldoHora * horasDiariasLV;
    sueldoSabado = sueldoHora * horasSabado;

    // Calcular sueldos semanales
    sueldoSemanalLV = sueldoHora * horasSemanalesLV;
    sueldoSemanalLS = sueldoHora * horasSemanalesLS;

    // Calcular sueldo quincenal
    sueldoQuincenal = salarioEmpleado / 2;

    // Mostrar resultados con dos decimales
    cout << fixed << setprecision(2);

    cout << "\n========== DATOS DEL EMPLEADO ==========" << endl;
    cout << "Nombre: " << nombreEmpleado << endl;
    cout << "Edad: " << edadEmpleado << endl;
    cout << "Sexo: " << sexoEmpleado << endl;
    cout << "Cargo: " << cargoEmpleado << endl;
    cout << "Salario mensual: L " << salarioEmpleado << endl;

    cout << "\n========== HORAS DE TRABAJO ==========" << endl;
    cout << "Horas diarias L-V: " << horasDiariasLV << endl;
    cout << "Horas del sabado: " << horasSabado << endl;
    cout << "Horas semanales L-V: " << horasSemanalesLV << endl;
    cout << "Horas semanales L-S: " << horasSemanalesLS << endl;
    cout << "Horas mensuales: " << horasMensuales << endl;

    cout << "\n========== DESGLOSE DE SUELDO ==========" << endl;
    cout << "Sueldo por segundo: L " << sueldoSegundo << endl;
    cout << "Sueldo por minuto: L " << sueldoMinuto << endl;
    cout << "Sueldo por hora: L " << sueldoHora << endl;
    cout << "Sueldo diario L-V: L " << sueldoDiarioLV << endl;
    cout << "Sueldo del sabado: L " << sueldoSabado << endl;
    cout << "Sueldo semanal L-V: L " << sueldoSemanalLV << endl;
    cout << "Sueldo semanal L-S: L " << sueldoSemanalLS << endl;
    cout << "Sueldo quincenal: L " << sueldoQuincenal << endl;
    cout << "Sueldo mensual: L " << salarioEmpleado << endl;

    return 0;
}