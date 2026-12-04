#include <iostream>
#include <iomanip>
using namespace std;

int main() {

    float parcial1, parcial2, parcial3, promedio;

    // Ciclo para registrar las notas de 5 estudiantes
    for (int i = 0; i < 5; i++) {

        cout << "\n===== ESTUDIANTE " << (i + 1) << " =====" << endl;

        // Ingreso de las calificaciones
        cout << "Ingrese nota del I Parcial: ";
        cin >> parcial1;

        cout << "Ingrese nota del II Parcial: ";
        cin >> parcial2;

        cout << "Ingrese nota del III Parcial: ";
        cin >> parcial3;

        // Calculo del promedio ponderado
        promedio = (parcial1 * 0.25) +
                   (parcial2 * 0.35) +
                   (parcial3 * 0.40);

        // Mostrar el promedio con dos decimales
        cout << fixed << setprecision(2);
        cout << "\nPromedio final: " << promedio << endl;

        // Clasificacion segun el promedio obtenido
        if (promedio >= 90) {
            cout << "Ponderacion: Sobresaliente" << endl;
        }
        else if (promedio >= 80) {
            cout << "Ponderacion: Notable" << endl;
        }
        else if (promedio >= 70) {
            cout << "Ponderacion: Aprobado" << endl;
        }
        else if (promedio >= 60) {
            cout << "Ponderacion: Regular" << endl;
        }
        else {
            cout << "Ponderacion: Reprobado" << endl;
        }
    }

    return 0;
}