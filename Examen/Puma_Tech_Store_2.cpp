// ================= PUMA TECH STORE 2.0 =================
// Autor: Kevin Antonio Sanchez Leon - 20231004812

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <cctype>
#include <ctime>
#include <cstdlib>
#include <cmath>

using namespace std;

// ================= CONSTANTES =================

// Cantidad de productos disponibles
const int TOTAL_PRODUCTOS = 12;

// Porcentaje del impuesto sobre ventas
const double ISV = 0.15;

// Tasa de cambio establecida
const double TASA_CAMBIO = 26.42;

// Comision por transferencias entre bancos diferentes
const double COMISION_ACH = 40.00;

// Descuento financiero por pago en efectivo
const double DESCUENTO_EFECTIVO = 0.02;

// ================= VECTORES =================

// Codigos de los productos
vector<int> codigos = {
    101, 102, 103,
    201, 202, 203,
    301, 302, 303,
    401, 402, 403};

// Nombres de los productos
vector<string> productos = {
    "Smartphone Puma A55",
    "iPhone Puma i13",
    "Puma Mini",
    "PumaBook 15",
    "PumaGamer X",
    "PumaDesk",
    "PumaTab",
    "PumaPad Air",
    "PumaPrint",
    "Audifonos Bluetooth",
    "Mouse inalambrico",
    "Teclado mecanico"};

// Categoria correspondiente a cada producto
vector<string> categorias = {
    "Celulares", "Celulares", "Celulares",
    "Laptops", "Laptops", "Laptops",
    "Tablets", "Tablets", "Tablets",
    "Accesorios", "Accesorios", "Accesorios"};

// Precios de los productos en lempiras
vector<double> precios = {
    6800, 19500, 1800,
    18900, 32500, 14800,
    7900, 16500, 4500,
    650, 350, 1250};

// Costos de adquisicion de los productos
// Valores ficticios establecidos para la simulacion
vector<double> costos = {
    5100, 15500, 1300,
    14500, 25000, 11000,
    5900, 12500, 3300,
    430, 230, 850};

// Inventario disponible por producto
vector<int> inventario = {
    18, 8, 20,
    10, 6, 7,
    12, 6, 9,
    30, 40, 15};

// Puntos obtenidos por cada unidad comprada
vector<int> puntos = {
    120, 250, 60,
    220, 350, 180,
    140, 230, 90,
    25, 15, 45};

// Cantidad vendida de cada producto
vector<int> unidadesVendidas(TOTAL_PRODUCTOS, 0);

// Ingresos acumulados por producto
vector<double> ingresosProductos(TOTAL_PRODUCTOS, 0);

// Descuentos acumulados por producto
vector<double> descuentosProductos(TOTAL_PRODUCTOS, 0);

// ================= CONTROL DE FACTURACION =================

// Numero correlativo de las facturas
int numeroFactura = 1;

// Matriz para almacenar el historial de ventas realizadas
vector<vector<double>> registroVentas;

// ================= FUNCIONES GENERALES =================

// Funcion para limpiar la pantalla
void limpiarPantalla()
{
    system("cls");
}

// Funcion para leer una linea y detectar el cierre de la entrada
void leerLinea(string &entrada)
{
    // Verificar que la lectura se realice correctamente
    if (!getline(cin, entrada))
    {
        cout << "\nEntrada cerrada. Finalizando el programa." << endl;

        // Finalizar la ejecucion del programa
        exit(0);
    }
}

// Funcion para pausar la pantalla
void pausarPantalla()
{
    string entrada;

    cout << "\nPresione ENTER para continuar...";

    // Esperar a que el usuario presione ENTER
    leerLinea(entrada);
}

// Funcion para redondear valores monetarios a dos decimales
double redondearMoneda(double monto)
{
    // Compensar pequeñas diferencias de precision decimal
    double ajuste;

    if (monto >= 0)
    {
        ajuste = 0.0000001;
    }
    else
    {
        ajuste = -0.0000001;
    }

    // Redondear el monto a dos decimales
    return round(monto * 100 + ajuste) / 100;
}

// Funcion para convertir lempiras a dolares
double convertirDolares(double monto)
{
    // Convertir y redondear el monto a dos decimales
    return redondearMoneda(monto / TASA_CAMBIO);
}

// ================= FECHA DEL SISTEMA =================

// Funcion para mostrar el dia y la fecha actual
void mostrarFecha()
{
    // Obtener la fecha y hora actual del sistema
    time_t ahora = time(0);

    // Obtener los datos de la fecha local
    tm *fecha = localtime(&ahora);

    // Vector con los dias de la semana
    vector<string> dias = {
        "Domingo",
        "Lunes",
        "Martes",
        "Miercoles",
        "Jueves",
        "Viernes",
        "Sabado"};

    // Mostrar el dia de la semana
    cout << "Dia: " << dias[fecha->tm_wday] << endl;

    // Mostrar la fecha en formato DD/MM/AAAA
    cout << "Fecha: "
         << right << setfill('0')
         << setw(2) << fecha->tm_mday << "/"
         << setw(2) << fecha->tm_mon + 1 << "/"
         << fecha->tm_year + 1900
         << setfill(' ') << left << endl;
}

// ================= VALIDACION DE ENTRADAS =================

// Funcion para solicitar y validar numeros enteros positivos o cero
int leerEntero(string mensaje, int minimo, int maximo)
{
    string entrada;
    long long valor;
    bool valido;

    while (true)
    {
        cout << mensaje;
        getline(cin, entrada);

        // Verificar si la entrada esta vacia
        if (entrada.empty())
        {
            cout << "Error: No puede dejar el campo vacio." << endl;
            continue;
        }

        // Reiniciar las variables de validacion
        valido = true;
        valor = 0;

        // Recorrer cada caracter ingresado
        for (size_t i = 0; i < entrada.length(); i++)
        {
            // Verificar que el caracter sea un numero
            if (entrada[i] < '0' || entrada[i] > '9')
            {
                valido = false;
                break;
            }

            // Convertir el caracter a un valor numerico
            valor = valor * 10 + (entrada[i] - '0');

            // Evitar valores demasiado grandes
            if (valor > maximo)
            {
                valido = false;
                break;
            }
        }

        // Verificar que la entrada sea valida y este dentro del rango
        if (valido && valor >= minimo && valor <= maximo)
        {
            return valor;
        }

        cout << "Error: Ingrese un numero entero entre "
             << minimo << " y " << maximo << "." << endl;
    }
}

// Funcion para validar confirmaciones de tipo S/N
bool leerConfirmacion(string mensaje)
{
    string respuesta;

    while (true)
    {
        // Solicitar la confirmacion
        cout << mensaje;
        getline(cin, respuesta);

        // Verificar si la respuesta es afirmativa
        if (respuesta == "S" || respuesta == "s")
        {
            return true;
        }

        // Verificar si la respuesta es negativa
        if (respuesta == "N" || respuesta == "n")
        {
            return false;
        }

        // Rechazar cualquier otra entrada
        cout << "Error: Ingrese solamente S o N." << endl;
    }
}

// Funcion para solicitar y validar montos monetarios
double leerMonto(string mensaje)
{
    string entrada;

    while (true)
    {
        cout << mensaje;
        getline(cin, entrada);

        // Verificar si la entrada esta vacia
        if (entrada.empty())
        {
            cout << "Error: No puede dejar el campo vacio." << endl;
            continue;
        }

        // Variables para validar y convertir el monto
        bool valido = true;
        bool puntoEncontrado = false;
        int decimales = 0;
        double monto = 0;
        double factor = 0.1;

        // Recorrer cada caracter ingresado
        for (size_t i = 0; i < entrada.length(); i++)
        {
            // Verificar si el caracter es un numero
            if (entrada[i] >= '0' && entrada[i] <= '9')
            {
                // Obtener el valor numerico del caracter
                int digito = entrada[i] - '0';

                // Procesar la parte entera
                if (!puntoEncontrado)
                {
                    monto = monto * 10 + digito;
                }
                else
                {
                    // Contar los decimales ingresados
                    decimales++;

                    // Permitir solamente dos decimales
                    if (decimales > 2)
                    {
                        valido = false;
                        break;
                    }

                    // Procesar la parte decimal
                    monto += digito * factor;
                    factor /= 10;
                }

                // Evitar montos excesivamente grandes
                if (monto > 10000000)
                {
                    valido = false;
                    break;
                }
            }
            // Permitir solamente un punto decimal
            else if (entrada[i] == '.' && !puntoEncontrado && i > 0)
            {
                puntoEncontrado = true;
            }
            else
            {
                valido = false;
                break;
            }
        }

        // Verificar que existan numeros despues del punto
        if (puntoEncontrado && decimales == 0)
        {
            valido = false;
        }

        // Retornar el monto validado y redondeado
        if (valido)
        {
            return redondearMoneda(monto);
        }

        cout << "Error: Ingrese un monto valido." << endl;
    }
}

// Funcion para validar el nombre del cliente
bool esNombreValido(string nombre)
{
    // Variable para comprobar que exista al menos una letra
    bool tieneLetras = false;

    // Recorrer cada caracter del nombre
    for (size_t i = 0; i < nombre.length(); i++)
    {
        // Verificar si el caracter es una letra
        if (isalpha(static_cast<unsigned char>(nombre[i])))
        {
            tieneLetras = true;
        }
        // Permitir espacios entre nombres y apellidos
        else if (nombre[i] == ' ')
        {
            continue;
        }
        // Rechazar numeros y caracteres especiales
        else
        {
            return false;
        }
    }

    // Retornar verdadero si contiene al menos una letra
    return tieneLetras;
}

// Funcion para solicitar y validar una referencia bancaria
string leerReferencia()
{
    string referencia;
    bool valida;

    while (true)
    {
        cout << "Numero de referencia: ";
        getline(cin, referencia);

        // Verificar que la referencia no este vacia
        if (referencia.empty())
        {
            cout << "Error: No puede dejar el campo vacio." << endl;
            continue;
        }

        valida = true;

        // Verificar que solamente contenga numeros
        for (size_t i = 0; i < referencia.length(); i++)
        {
            if (referencia[i] < '0' || referencia[i] > '9')
            {
                valida = false;
                break;
            }
        }

        // Retornar la referencia validada
        if (valida)
        {
            return referencia;
        }

        cout << "Error: Ingrese solamente numeros." << endl;
    }
}

// Funcion para validar un numero de tarjeta ficticio
string leerTarjeta()
{
    string numero;
    bool valido;

    while (true)
    {
        cout << "\nIngrese 0 para cancelar." << endl;
        cout << "Numero de tarjeta de prueba: ";
        getline(cin, numero);

        // Permitir cancelar la operacion
        if (numero == "0")
        {
            return "";
        }

        // Verificar que tenga exactamente 16 digitos
        if (numero.length() != 16)
        {
            cout << "Error: Debe ingresar 16 digitos." << endl;
            continue;
        }

        valido = true;

        // Verificar que solamente contenga numeros
        for (size_t i = 0; i < numero.length(); i++)
        {
            if (numero[i] < '0' || numero[i] > '9')
            {
                valido = false;
                break;
            }
        }

        // Retornar solamente los ultimos cuatro digitos
        if (valido)
        {
            return numero.substr(12, 4);
        }

        cout << "Error: Ingrese solamente numeros." << endl;
    }
}

// ================= SELECCION DE BANCOS =================

// Funcion para seleccionar un banco mediante un menu
string seleccionarBanco(string titulo)
{
    // Vector con los bancos disponibles
    vector<string> bancos = {
        "BAC",
        "Ficohsa",
        "Atlantida",
        "Banpais",
        "Davivienda",
        "Banco de Occidente",
        "Banco Promerica",
        "Banco Lafise"};

    int opcion;

    cout << "\n"
         << string(46, '=') << endl;
    cout << titulo << endl;
    cout << string(46, '=') << endl;

    // Recorrer el vector para mostrar los bancos
    for (size_t i = 0; i < bancos.size(); i++)
    {
        cout << i + 1 << ". " << bancos[i] << endl;
    }

    cout << "0. Cancelar" << endl;
    cout << string(46, '=') << endl;

    // Solicitar y validar la opcion
    opcion = leerEntero("Seleccione una opcion: ", 0, bancos.size());

    // Cancelar la seleccion
    if (opcion == 0)
    {
        return "";
    }

    // Retornar el nombre del banco seleccionado
    return bancos[opcion - 1];
}

// ================= REGISTRO DEL CLIENTE =================

// Funcion para solicitar los datos del cliente
void registrarCliente(string &nombre, int &tipoCliente,
                      char &genero, int &edad)
{
    cout << "\n=====================================" << endl;
    cout << "         REGISTRO DEL CLIENTE        " << endl;
    cout << "=====================================" << endl;

    // Solicitar y validar el nombre del cliente
    do
    {
        cout << "Nombre del cliente: ";
        getline(cin, nombre);

        // Verificar si el nombre ingresado es valido
        if (!esNombreValido(nombre))
        {
            cout << "Error: Ingrese solamente letras y espacios." << endl;
        }

    } while (!esNombreValido(nombre));

    // Mostrar los tipos de clientes disponibles
    cout << "\nTipos de clientes:" << endl;
    cout << "1. Estudiante" << endl;
    cout << "2. Profesional" << endl;
    cout << "3. Corporativo" << endl;

    // Validar el tipo de cliente
    tipoCliente = leerEntero("Seleccione una opcion: ", 1, 3);

    // Variable temporal para validar el genero
    string entradaGenero;

    // Solicitar y validar el genero del cliente
    do
    {
        cout << "\nIngrese su genero (M/F): ";
        getline(cin, entradaGenero);

        if (entradaGenero == "M" || entradaGenero == "m")
        {
            genero = 'M';
            break;
        }
        else if (entradaGenero == "F" || entradaGenero == "f")
        {
            genero = 'F';
            break;
        }
        else
        {
            cout << "Error: Ingrese M o F." << endl;
        }

    } while (true);

    // Solicitar y validar la edad
    edad = leerEntero("Ingrese su edad: ", 18, 100);

    cout << "\nCliente registrado correctamente." << endl;
}

// ================= CATALOGO DE PRODUCTOS =================

// Funcion para mostrar todos los productos disponibles
void mostrarCatalogo(string categoria = "")
{
    cout << "\n"
         << string(75, '=') << endl;
    // Mostrar el titulo segun la categoria seleccionada
    if (categoria.empty())
    {
        cout << "                  CATALOGO DE PRODUCTOS" << endl;
    }
    else
    {
        cout << "                  CATEGORIA: " << categoria << endl;
    }
    cout << string(75, '=') << endl;
    // Encabezados de la tabla
    cout << left
         << setw(8) << "Codigo"
         << setw(25) << "Producto"
         << setw(15) << "Precio (L)"
         << setw(15) << "Disponible"
         << setw(12) << "Puntos"
         << endl;

    cout << string(75, '-') << endl;

    // Recorrer los vectores de productos
    for (int i = 0; i < TOTAL_PRODUCTOS; i++)
    {
        // Mostrar solamente los productos de la categoria seleccionada
        if (categoria != "" && categorias[i] != categoria)
        {
            continue;
        }
        // Mostrar la informacion correspondiente a cada producto
        cout << left
             << setw(8) << codigos[i]
             << setw(25) << productos[i]
             << setw(15) << precios[i];

        // Verificar si el producto tiene existencias
        if (inventario[i] == 0)
        {
            cout << setw(15) << "Agotado";
        }
        else
        {
            cout << setw(15) << inventario[i];
        }

        // Mostrar los puntos que genera cada unidad
        cout << setw(12) << puntos[i] << endl;
    }

    cout << string(75, '=') << endl;
}
// ================= SELECCIONAR CATEGORIA =================

// Funcion reutilizable para seleccionar una categoria
string seleccionarCategoria()
{
    int opcion;

    limpiarPantalla();

    cout << "========================================" << endl;
    cout << "          MENU DE CATEGORIAS" << endl;
    cout << "========================================" << endl;
    cout << "1. Celulares" << endl;
    cout << "2. Laptops y Computadoras" << endl;
    cout << "3. Tablets y Equipos" << endl;
    cout << "4. Accesorios" << endl;
    cout << "5. Regresar" << endl;
    cout << "========================================" << endl;

    // Solicitar y validar la opcion
    opcion = leerEntero("Seleccione una opcion: ", 1, 5);

    // Retornar la categoria seleccionada
    switch (opcion)
    {
    case 1:
        return "Celulares";

    case 2:
        return "Laptops";

    case 3:
        return "Tablets";

    case 4:
        return "Accesorios";

    case 5:
        return "";
    }

    return "";
}

// ================= MENU DEL CATALOGO =================

// Funcion para consultar productos por categorias
void menuCatalogo()
{
    string categoria;

    while (true)
    {
        // Seleccionar una categoria
        categoria = seleccionarCategoria();

        // Regresar al menu anterior
        if (categoria.empty())
        {
            break;
        }

        // Mostrar los productos de la categoria
        limpiarPantalla();
        mostrarCatalogo(categoria);
        pausarPantalla();
    }
}

// ================= BUSQUEDA LINEAL =================

// Funcion para buscar un producto mediante su codigo
int buscarProducto(int codigoBuscado)
{
    // Recorrer el vector de codigos
    for (int i = 0; i < TOTAL_PRODUCTOS; i++)
    {
        // Comparar el codigo ingresado con el codigo actual
        if (codigos[i] == codigoBuscado)
        {
            // Retornar la posicion del producto encontrado
            return i;
        }
    }

    // Retornar -1 si el producto no existe
    return -1;
}

// ================= DESCUENTOS DEL CLIENTE =================

// Funcion para calcular el porcentaje de descuento por producto
double calcularDescuentoProducto(int posicion, int tipoCliente, char genero, int edad)
{
    double descuento = 0;

    // Descuento por tipo de cliente
    if (tipoCliente == 1 && categorias[posicion] == "Accesorios")
    {
        descuento += 0.08;
    }
    else if (tipoCliente == 2 && categorias[posicion] == "Laptops")
    {
        descuento += 0.10;
    }
    else if (tipoCliente == 3 && categorias[posicion] == "Tablets")
    {
        descuento += 0.12;
    }

    // Descuento por genero
    if (genero == 'F' && categorias[posicion] == "Accesorios")
    {
        descuento += 0.10;
    }
    else if (genero == 'M' && categorias[posicion] == "Laptops")
    {
        descuento += 0.05;
    }

    // Descuento adicional por tercera edad
    if (edad >= 60)
    {
        descuento += 0.10;
    }

    // Retornar el porcentaje acumulado
    return descuento;
}

// Funcion para calcular los descuentos acumulados del carrito
double calcularDescuentosCliente(vector<vector<int>> &carrito, int tipoCliente, char genero, int edad)
{
    double totalDescuentos = 0;

    // Recorrer los productos del carrito
    for (size_t i = 0; i < carrito.size(); i++)
    {
        // Obtener la posicion y cantidad del producto
        int posicion = carrito[i][0];
        int cantidad = carrito[i][1];

        // Calcular el importe del producto
        double importe = precios[posicion] * cantidad;

        // Obtener el porcentaje de descuento correspondiente
        double porcentaje = calcularDescuentoProducto(
            posicion, tipoCliente, genero, edad);

        // Acumular el descuento monetario
        totalDescuentos += importe * porcentaje;
    }

    // Retornar el total de descuentos en lempiras
    return totalDescuentos;
}

// ================= PROMOCIONES ESPECIALES =================

// Funcion para aplicar descuentos por combos
void aplicarCombo(int codigo1, int codigo2, double porcentaje, vector<int> &cantidadesCombo, vector<double> &descuentos)
{
    // Buscar las posiciones de los productos
    int posicion1 = buscarProducto(codigo1);
    int posicion2 = buscarProducto(codigo2);

    // Verificar que ambos productos existan
    if (posicion1 == -1 || posicion2 == -1)
    {
        return;
    }

    // Obtener la cantidad disponible de cada producto
    int cantidad1 = cantidadesCombo[posicion1];
    int cantidad2 = cantidadesCombo[posicion2];

    int cantidadCombos;

    // Determinar cuantos combos se pueden formar
    if (cantidad1 < cantidad2)
    {
        cantidadCombos = cantidad1;
    }
    else
    {
        cantidadCombos = cantidad2;
    }

    // Calcular el descuento de cada producto
    descuentos[posicion1] += precios[posicion1] * cantidadCombos * porcentaje;

    descuentos[posicion2] += precios[posicion2] * cantidadCombos * porcentaje;

    // Evitar utilizar las mismas unidades en otro combo
    cantidadesCombo[posicion1] -= cantidadCombos;
    cantidadesCombo[posicion2] -= cantidadCombos;
}

// Funcion para calcular las promociones especiales
vector<double> calcularPromocionesEspeciales(
    vector<vector<int>> &carrito)
{
    // Vector para almacenar las cantidades compradas
    vector<int> cantidadesCombo(TOTAL_PRODUCTOS, 0);

    // Vector para almacenar los descuentos por producto
    vector<double> descuentos(TOTAL_PRODUCTOS, 0);

    int totalAccesorios = 0;

    // Recorrer los productos del carrito
    for (size_t i = 0; i < carrito.size(); i++)
    {
        int posicion = carrito[i][0];
        int cantidad = carrito[i][1];

        // Almacenar las cantidades compradas
        cantidadesCombo[posicion] += cantidad;

        // Contar las unidades de accesorios
        if (categorias[posicion] == "Accesorios")
        {
            totalAccesorios += cantidad;
        }
    }

    // Combo Gaming: PumaGamer X + Teclado
    aplicarCombo(202, 403, 0.07, cantidadesCombo, descuentos);

    // Combo Movil: Smartphone + Audifonos
    aplicarCombo(101, 401, 0.05, cantidadesCombo, descuentos);

    // Combo Movil: iPhone + Audifonos
    aplicarCombo(102, 401, 0.05, cantidadesCombo, descuentos);

    // Combo Movil: Puma Mini + Audifonos
    aplicarCombo(103, 401, 0.05, cantidadesCombo, descuentos);

    // Combo Oficina: Computadora + Impresora
    aplicarCombo(203, 303, 0.06, cantidadesCombo, descuentos);

    // Descuento por comprar mas de 3 accesorios
    if (totalAccesorios > 3)
    {
        // Recorrer nuevamente el carrito
        for (size_t i = 0; i < carrito.size(); i++)
        {
            int posicion = carrito[i][0];
            int cantidad = carrito[i][1];

            // Aplicar descuento a los accesorios
            if (categorias[posicion] == "Accesorios")
            {
                descuentos[posicion] += precios[posicion] * cantidad * 0.04;
            }
        }
    }

    // Retornar los descuentos de cada producto
    return descuentos;
}

// ================= DESCUENTOS ADICIONALES =================

// Funcion para contar las categorias diferentes del carrito
int contarCategorias(vector<vector<int>> &carrito)
{
    // Vector para almacenar las categorias encontradas
    vector<string> categoriasCompradas;

    // Recorrer los productos del carrito
    for (size_t i = 0; i < carrito.size(); i++)
    {
        // Obtener la posicion del producto
        int posicion = carrito[i][0];

        // Obtener la categoria del producto
        string categoria = categorias[posicion];

        // Variable para verificar si la categoria ya existe
        bool encontrada = false;

        // Buscar la categoria dentro del vector
        for (size_t j = 0; j < categoriasCompradas.size(); j++)
        {
            if (categoriasCompradas[j] == categoria)
            {
                encontrada = true;
                break;
            }
        }

        // Agregar la categoria solamente si no existe
        if (!encontrada)
        {
            categoriasCompradas.push_back(categoria);
        }
    }

    // Retornar la cantidad de categorias diferentes
    return categoriasCompradas.size();
}

// Funcion para calcular los descuentos adicionales de la compra
void calcularDescuentosCompra(vector<vector<int>> &carrito, double subtotal, double &descuentoMonto, double &descuentoCategorias)
{
    // Inicializar los descuentos
    descuentoMonto = 0;
    descuentoCategorias = 0;

    // Verificar el monto total de la compra
    if (subtotal > 10000)
    {
        descuentoMonto = subtotal * 0.04;
    }
    else if (subtotal > 5000)
    {
        descuentoMonto = subtotal * 0.02;
    }

    // Obtener la cantidad de categorias diferentes
    int cantidadCategorias = contarCategorias(carrito);

    // Aplicar descuento por comprar en 3 o mas categorias
    if (cantidadCategorias >= 3)
    {
        descuentoCategorias = subtotal * 0.03;
    }
}

// ================= ACUMULACION DE PUNTOS =================

// Funcion para calcular los puntos generados por la compra
int calcularPuntos(vector<vector<int>> &carrito)
{
    // Variable para acumular los puntos
    int totalPuntos = 0;

    // Recorrer los productos de la matriz del carrito
    for (size_t i = 0; i < carrito.size(); i++)
    {
        // Obtener la posicion del producto
        int posicion = carrito[i][0];

        // Obtener la cantidad comprada
        int cantidad = carrito[i][1];

        // Multiplicar los puntos del producto por la cantidad
        totalPuntos += puntos[posicion] * cantidad;
    }

    // Retornar los puntos totales de la compra
    return totalPuntos;
}

// ================= CANJE DE PUNTOS =================

// Funcion para obtener el descuento segun los puntos canjeados
double calcularDescuentoCanje(int puntosCanjeados)
{
    if (puntosCanjeados == 300)
    {
        return 200.00;
    }
    else if (puntosCanjeados == 200)
    {
        return 120.00;
    }
    else if (puntosCanjeados == 100)
    {
        return 50.00;
    }

    // No se realiza ningun canje
    return 0;
}

// Funcion para seleccionar el canje de puntos
int seleccionarCanje(int puntosGenerados)
{
    int opcion;
    int opcionMaxima = 0;

    cout << "\n==============================================" << endl;
    cout << "               CANJE DE PUNTOS" << endl;
    cout << "==============================================" << endl;

    cout << "Puntos disponibles: " << puntosGenerados << endl;

    // Verificar si tiene suficientes puntos
    if (puntosGenerados < 100)
    {
        cout << "\nNo tiene suficientes puntos para canjear." << endl;
        return 0;
    }

    // Mostrar las opciones disponibles
    cout << "\n0. No canjear puntos" << endl;

    if (puntosGenerados >= 100)
    {
        cout << "1. Canjear 100 puntos por L 50.00" << endl;
        opcionMaxima = 1;
    }

    if (puntosGenerados >= 200)
    {
        cout << "2. Canjear 200 puntos por L 120.00" << endl;
        opcionMaxima = 2;
    }

    if (puntosGenerados >= 300)
    {
        cout << "3. Canjear 300 puntos por L 200.00" << endl;
        opcionMaxima = 3;
    }

    // Solicitar y validar la opcion
    opcion = leerEntero("Seleccione una opcion: ", 0, opcionMaxima);

    // Retornar la cantidad de puntos seleccionada
    switch (opcion)
    {
    case 1:
        return 100;

    case 2:
        return 200;

    case 3:
        return 300;

    default:
        return 0;
    }
}

// ================= AGREGAR PRODUCTOS AL CARRITO =================

void agregarProductosCategoria(vector<vector<int>> &carrito, string categoria)
{
    int codigo;
    int posicion;
    int cantidad;
    int cantidadEnCarrito;
    int disponible;
    int filaEncontrada;

    while (true)
    {
        // Limpiar la pantalla antes de mostrar el catalogo
        limpiarPantalla();

        // Mostrar el catalogo de productos
        mostrarCatalogo(categoria);

        cout << "\nIngrese 0 para regresar al menu de categorias." << endl;

        // Solicitar el codigo del producto
        codigo = leerEntero("Codigo del producto: ", 0, 999);

        // Regresar al menu de compras
        if (codigo == 0)
        {
            break;
        }

        // Buscar el producto mediante busqueda lineal
        posicion = buscarProducto(codigo);

        // Verificar si el producto existe
        if (posicion == -1)
        {
            cout << "\nProducto no encontrado." << endl;
            pausarPantalla();
            continue;
        }
        // Verificar que el producto pertenezca a la categoria
        if (categorias[posicion] != categoria)
        {
            cout << "\nEl producto no pertenece a esta categoria." << endl;
            pausarPantalla();
            continue;
        }

        // Verificar si el producto esta agotado
        if (inventario[posicion] == 0)
        {
            cout << "\nProducto agotado." << endl;
            pausarPantalla();
            continue;
        }

        // Reiniciar las variables de busqueda
        cantidadEnCarrito = 0;
        filaEncontrada = -1;

        // Buscar si el producto ya existe en el carrito
        for (size_t i = 0; i < carrito.size(); i++)
        {
            if (carrito[i][0] == posicion)
            {
                cantidadEnCarrito = carrito[i][1];
                filaEncontrada = i;
                break;
            }
        }

        // Calcular las unidades disponibles para agregar
        disponible = inventario[posicion] - cantidadEnCarrito;

        // Verificar si quedan unidades disponibles
        if (disponible == 0)
        {
            cout << "\nStock insuficiente." << endl;
            pausarPantalla();
            continue;
        }

        // Limpiar la pantalla para mostrar el producto seleccionado
        limpiarPantalla();

        cout << "========================================" << endl;
        cout << "         PRODUCTO SELECCIONADO" << endl;
        cout << "========================================" << endl;

        // Mostrar informacion del producto
        cout << "Codigo: " << codigos[posicion] << endl;
        cout << "Producto: " << productos[posicion] << endl;
        cout << "Categoria: " << categorias[posicion] << endl;
        cout << "Precio: L " << precios[posicion] << endl;
        cout << "En carrito: " << cantidadEnCarrito << endl;
        cout << "Disponible: " << disponible << endl;
        cout << "========================================" << endl;

        // Permitir cancelar la seleccion del producto
        cout << "\nIngrese 0 para regresar al catalogo." << endl;

        // Solicitar la cantidad
        cantidad = leerEntero("Cantidad: ", 0, 1000);

        // Regresar al catalogo sin agregar el producto
        if (cantidad == 0)
        {
            continue;
        }

        // Validar que la cantidad no supere el inventario
        if (cantidad > disponible)
        {
            cout << "\nStock insuficiente." << endl;
            pausarPantalla();
            continue;
        }

        // Verificar si el producto ya estaba en el carrito
        if (filaEncontrada != -1)
        {
            // Acumular la cantidad en la misma fila
            carrito[filaEncontrada][1] += cantidad;
        }
        else
        {
            // Agregar una nueva fila a la matriz
            carrito.push_back({posicion, cantidad});
        }

        // Mostrar confirmacion de la operacion
        cout << "\nProducto agregado correctamente." << endl;
        cout << "Importe: L " << precios[posicion] * cantidad << endl;

        // Permitir leer la confirmacion antes de regresar
        pausarPantalla();
    }
}

// ================= MENU PARA AGREGAR PRODUCTOS =================

// Funcion para seleccionar una categoria y realizar compras
void agregarProductos(vector<vector<int>> &carrito)
{
    string categoria;

    while (true)
    {
        // Seleccionar la categoria de productos
        categoria = seleccionarCategoria();

        // Regresar al menu de compras
        if (categoria.empty())
        {
            break;
        }

        // Agregar productos de la categoria seleccionada
        agregarProductosCategoria(carrito, categoria);
    }
}

// ================= MOSTRAR CARRITO =================

// Funcion para mostrar los productos del carrito o factura
void mostrarCarrito(vector<vector<int>> &carrito,
                    bool esFactura = false)
{
    double subtotal = 0;
    double importe;

    // Determinar el ancho de la tabla
    int ancho = 88;

    if (esFactura)
    {
        ancho = 75;
    }

    cout << "\n"
         << string(ancho, '=') << endl;

    // Mostrar el encabezado correspondiente
    if (esFactura)
    {
        cout << "                     DETALLE DE PRODUCTOS" << endl;
    }
    else
    {
        cout << "                         CARRITO DE COMPRAS" << endl;
    }

    cout << string(ancho, '=') << endl;

    // Verificar si el carrito esta vacio
    if (carrito.empty())
    {
        cout << "El carrito esta vacio." << endl;
        return;
    }

    // Establecer el formato monetario
    cout << fixed << setprecision(2);

    // Encabezados de la tabla
    cout << left
         << setw(8) << "Codigo"
         << setw(25) << "Producto"
         << setw(12) << "Cantidad"
         << setw(15) << "Precio (L)"
         << setw(15) << "Importe (L)";

    // Mostrar existencias solamente en el carrito
    if (!esFactura)
    {
        cout << setw(13) << "Disponible";
    }

    cout << endl;
    cout << string(ancho, '-') << endl;

    // Recorrer las filas de la matriz
    for (size_t i = 0; i < carrito.size(); i++)
    {
        // Obtener la posicion y cantidad del producto
        int posicion = carrito[i][0];
        int cantidad = carrito[i][1];

        // Calcular el importe del producto
        importe = precios[posicion] * cantidad;

        // Acumular el subtotal
        subtotal += importe;

        // Mostrar la informacion del producto
        cout << left
             << setw(8) << codigos[posicion]
             << setw(25) << productos[posicion]
             << setw(12) << cantidad
             << setw(15) << precios[posicion]
             << setw(15) << importe;

        // Mostrar existencias solamente en el carrito
        if (!esFactura)
        {
            cout << setw(13)
                 << inventario[posicion] - cantidad;
        }

        cout << endl;
    }

    cout << string(ancho, '-') << endl;

    // Mostrar el subtotal original
    cout << "Subtotal: L " << subtotal << endl;

    cout << string(ancho, '=') << endl;
}

// ================= CALCULAR RESUMEN DE COMPRA =================

// Funcion para centralizar los calculos de la compra
vector<double> calcularResumenCompra(
    vector<vector<int>> &carrito,
    int tipoCliente, char genero, int edad,
    int &puntosCanjeados,
    vector<double> &descuentosPromocionales)
{
    double subtotal = 0;
    double promociones = 0;
    double descuentoMonto = 0;
    double descuentoCategorias = 0;

    // Calcular el subtotal de los productos
    for (size_t i = 0; i < carrito.size(); i++)
    {
        subtotal += precios[carrito[i][0]] * carrito[i][1];
    }

    // Calcular los descuentos del cliente
    double descuentos = calcularDescuentosCliente(
        carrito, tipoCliente, genero, edad);

    // Obtener los descuentos promocionales
    descuentosPromocionales =
        calcularPromocionesEspeciales(carrito);

    // Acumular las promociones
    for (int i = 0; i < TOTAL_PRODUCTOS; i++)
    {
        promociones += descuentosPromocionales[i];
    }

    // Calcular los descuentos generales de la compra
    calcularDescuentosCompra(
        carrito, subtotal,
        descuentoMonto, descuentoCategorias);

    // Calcular los puntos generados
    int puntosGenerados = calcularPuntos(carrito);

    // Validar los puntos que se desean canjear
    if (puntosCanjeados > puntosGenerados)
    {
        puntosCanjeados = 0;
    }

    // Calcular el descuento por canje
    double descuentoCanje =
        calcularDescuentoCanje(puntosCanjeados);

    // Acumular todos los descuentos comerciales
    double totalDescuentos = redondearMoneda(
        descuentos + promociones + descuentoMonto +
        descuentoCategorias + descuentoCanje);

    // Calcular el subtotal despues de descuentos
    double subtotalNeto = redondearMoneda(
        subtotal - totalDescuentos);

    // Calcular el impuesto
    double impuesto = redondearMoneda(subtotalNeto * ISV);

    // Calcular el total de la compra
    double total = redondearMoneda(subtotalNeto + impuesto);

    // Retornar todos los resultados en un vector
    return {
        subtotal,
        descuentos,
        promociones,
        descuentoMonto,
        descuentoCategorias,
        descuentoCanje,
        subtotalNeto,
        impuesto,
        total,
        double(puntosGenerados),
        totalDescuentos};
}

// ================= MOSTRAR PREFACTURA =================

// Funcion para mostrar el resumen de la compra
double mostrarPrefactura(vector<vector<int>> &carrito,
                         int tipoCliente, char genero, int edad, int puntosCanjeados = 0, bool esFactura = false)
{
    // Verificar si el carrito esta vacio
    if (carrito.empty())
    {
        cout << "\nEl carrito esta vacio." << endl;
        return 0;
    }

    // Mostrar los productos segun el formato solicitado
    mostrarCarrito(carrito, esFactura);

    // Vector para almacenar las promociones por producto
    vector<double> descuentosPromocionales;

    // Obtener todos los calculos de la compra
    vector<double> resumen = calcularResumenCompra(
        carrito, tipoCliente, genero, edad,
        puntosCanjeados, descuentosPromocionales);

    // Recuperar los valores del vector
    double descuentos = resumen[1];
    double promociones = resumen[2];
    double descuentoMonto = resumen[3];
    double descuentoCategorias = resumen[4];
    double descuentoCanje = resumen[5];
    double subtotalNeto = resumen[6];
    double impuesto = resumen[7];
    double total = resumen[8];
    int puntosGenerados = int(resumen[9]);

    // Convertir el total a dolares
    double totalDolares = convertirDolares(total);

    cout << "\n========== RESUMEN DE COMPRA ==========" << endl;

    // Mostrar el dia y la fecha actual
    mostrarFecha();
    cout << string(40, '-') << endl;

    // Mostrar los descuentos solamente si aplican
    if (descuentos > 0)
    {
        cout << left << setw(30) << "Descuentos cliente:" << "L " << descuentos << endl;
    }
    // Mostrar las promociones solamente si aplican
    if (promociones > 0)
    {
        cout << left << setw(30) << "Promociones especiales:" << "L " << promociones << endl;
    }

    // Mostrar descuento por monto solamente si aplica
    if (descuentoMonto > 0)
    {
        cout << left << setw(30) << "Descuento por compra:" << "L " << descuentoMonto << endl;
    }

    // Mostrar descuento por categorias solamente si aplica
    if (descuentoCategorias > 0)
    {
        cout << left << setw(30) << "Descuento por categorias:" << "L " << descuentoCategorias << endl;
    }
    // Mostrar el descuento por canje solamente si aplica
    if (descuentoCanje > 0)
    {
        cout << left << setw(30) << "Canje de puntos:" << "L " << descuentoCanje << endl;
    }
    // Mostrar el desglose de la compra
    cout << left << setw(30) << "Subtotal neto:" << "L " << subtotalNeto << endl;

    cout << left << setw(30) << "ISV (15%):" << "L " << impuesto << endl;

    cout << string(46, '-') << endl;

    // Mostrar el total en lempiras
    cout << left << setw(30) << "Total en lempiras:"
         << "L " << total << endl;

    // Mostrar el total equivalente en dolares
    cout << left << setw(30) << "Total en dolares:"
         << "$ " << totalDolares << endl;

    cout << string(46, '-') << endl;

    // Mostrar los puntos generados por la compra
    cout << left << setw(30) << "Puntos generados:" << puntosGenerados << " pts" << endl;

    // Mostrar los puntos utilizados y restantes
    if (descuentoCanje > 0)
    {
        cout << left << setw(30) << "Puntos canjeados:"
             << puntosCanjeados << " pts" << endl;

        cout << left << setw(30) << "Puntos restantes:"
             << puntosGenerados - puntosCanjeados << " pts" << endl;
    }

    cout << string(46, '=') << endl;
    // Retornar el total de la compra
    return total;
}

// ================= MODIFICAR CANTIDAD =================

// Funcion para modificar la cantidad de un producto del carrito
void modificarCantidad(vector<vector<int>> &carrito)
{
    int codigo;
    int posicion;
    int nuevaCantidad;
    int filaEncontrada = -1;

    // Verificar si el carrito esta vacio
    if (carrito.empty())
    {
        cout << "\nEl carrito esta vacio." << endl;
        return;
    }

    // Mostrar los productos del carrito
    mostrarCarrito(carrito);

    // Solicitar el codigo del producto que se desea modificar
    cout << "\nIngrese 0 para regresar." << endl;

    codigo = leerEntero("Codigo del producto: ", 0, 999);

    // Cancelar la operacion
    if (codigo == 0)
    {
        return;
    }

    // Buscar la posicion del producto en los vectores
    posicion = buscarProducto(codigo);

    // Verificar si el producto existe
    if (posicion == -1)
    {
        cout << "\nProducto no encontrado." << endl;
        return;
    }

    // Buscar el producto dentro de la matriz del carrito
    for (size_t i = 0; i < carrito.size(); i++)
    {
        if (carrito[i][0] == posicion)
        {
            filaEncontrada = i;
            break;
        }
    }

    // Verificar si el producto esta en el carrito
    if (filaEncontrada == -1)
    {
        cout << "\nEl producto no se encuentra en el carrito." << endl;
        return;
    }

    // Limpiar la pantalla
    limpiarPantalla();

    cout << "========================================" << endl;
    cout << "          MODIFICAR CANTIDAD" << endl;
    cout << "========================================" << endl;

    // Mostrar la informacion del producto seleccionado
    cout << "Codigo: " << codigos[posicion] << endl;
    cout << "Producto: " << productos[posicion] << endl;
    cout << "Precio: L " << precios[posicion] << endl;
    cout << "Cantidad actual: " << carrito[filaEncontrada][1] << endl;
    cout << "Cantidad maxima: " << inventario[posicion] << endl;

    cout << "========================================" << endl;
    cout << "\nIngrese 0 para cancelar." << endl;

    // Solicitar la nueva cantidad
    nuevaCantidad = leerEntero("Nueva cantidad: ", 0, 1000);

    // Cancelar la modificacion
    if (nuevaCantidad == 0)
    {
        return;
    }

    // Validar que la nueva cantidad no supere el inventario
    if (nuevaCantidad > inventario[posicion])
    {
        cout << "\nStock insuficiente." << endl;
        return;
    }

    // Actualizar la cantidad en la matriz
    carrito[filaEncontrada][1] = nuevaCantidad;

    // Mostrar la confirmacion
    cout << "\nCantidad modificada correctamente." << endl;
    cout << "Nueva cantidad: " << nuevaCantidad << endl;
    cout << "Nuevo importe: L "
         << precios[posicion] * nuevaCantidad << endl;
}

// ================= ELIMINAR PRODUCTO =================

// Funcion para eliminar un producto del carrito
void eliminarProducto(vector<vector<int>> &carrito)
{
    int codigo;
    int posicion;
    int filaEncontrada = -1;
    int confirmacion;
    int cantidadEliminar;

    // Verificar si el carrito esta vacio
    if (carrito.empty())
    {
        cout << "\nEl carrito esta vacio." << endl;
        return;
    }

    // Mostrar los productos del carrito
    mostrarCarrito(carrito);

    cout << "\nIngrese 0 para regresar." << endl;

    // Solicitar el codigo del producto
    codigo = leerEntero("Codigo del producto: ", 0, 999);

    // Cancelar la operacion
    if (codigo == 0)
    {
        return;
    }

    // Buscar el producto en los vectores
    posicion = buscarProducto(codigo);

    // Verificar si el producto existe
    if (posicion == -1)
    {
        cout << "\nProducto no encontrado." << endl;
        return;
    }

    // Buscar el producto dentro de la matriz del carrito
    for (size_t i = 0; i < carrito.size(); i++)
    {
        if (carrito[i][0] == posicion)
        {
            filaEncontrada = i;
            break;
        }
    }

    // Verificar si el producto esta en el carrito
    if (filaEncontrada == -1)
    {
        cout << "\nEl producto no se encuentra en el carrito." << endl;
        return;
    }

    // Limpiar la pantalla
    limpiarPantalla();

    cout << "========================================" << endl;
    cout << "           ELIMINAR PRODUCTO" << endl;
    cout << "========================================" << endl;

    // Mostrar los datos del producto seleccionado
    cout << "Codigo: " << codigos[posicion] << endl;
    cout << "Producto: " << productos[posicion] << endl;
    cout << "Cantidad: " << carrito[filaEncontrada][1] << endl;
    cout << "Precio: L " << precios[posicion] << endl;
    cout << "Importe: L "
         << precios[posicion] * carrito[filaEncontrada][1]
         << endl;
    // Solicitar la cantidad de unidades que desea eliminar
    cout << "\nIngrese 0 para cancelar." << endl;

    cantidadEliminar = leerEntero(
        "Cantidad a eliminar: ", 0, carrito[filaEncontrada][1]);

    // Cancelar la operacion si ingresa 0
    if (cantidadEliminar == 0)
    {
        cout << "\nOperacion cancelada." << endl;
        return;
    }
    // Solicitar confirmacion
    cout << "\nDesea eliminar este producto?" << endl;
    cout << "1. Si" << endl;
    cout << "2. No" << endl;

    confirmacion = leerEntero("Seleccione una opcion: ", 1, 2);

    // Cancelar la eliminacion
    if (confirmacion == 2)
    {
        cout << "\nOperacion cancelada." << endl;
        return;
    }

    // Restar las unidades que el cliente desea eliminar
    carrito[filaEncontrada][1] -= cantidadEliminar;

    // Verificar si ya no quedan unidades del producto
    if (carrito[filaEncontrada][1] == 0)
    {
        // Desplazar las filas hacia la izquierda
        for (size_t i = filaEncontrada; i + 1 < carrito.size(); i++)
        {
            carrito[i] = carrito[i + 1];
        }

        // Eliminar la ultima fila de la matriz
        carrito.pop_back();

        cout << "\nProducto eliminado completamente del carrito." << endl;
    }
    else
    {
        // Mostrar las unidades eliminadas y restantes
        cout << "\nUnidades eliminadas correctamente." << endl;
        cout << "Cantidad eliminada: " << cantidadEliminar << endl;
        cout << "Cantidad restante: "
             << carrito[filaEncontrada][1] << endl;
    }
}

// ================= DESCUENTOS FINANCIEROS =================

// Funcion para calcular el descuento segun el metodo de pago
double calcularDescuentoFinanciero(double total, int metodoPago)
{
    double descuento = 0;

    // Aplicar descuento por pago en efectivo
    if (metodoPago == 1)
    {
        descuento = total * DESCUENTO_EFECTIVO;
    }

    // Retornar el descuento redondeado
    return redondearMoneda(descuento);
}

// ================= METODO DE PAGO EFECTIVO =================

// Funcion para procesar pagos en efectivo
bool pagarEfectivo(double total, double &montoRecibido, double &cambio)
{
    // Reiniciar las variables del pago
    montoRecibido = 0;
    cambio = 0;

    limpiarPantalla();

    cout << string(46, '=') << endl;
    cout << "              PAGO EN EFECTIVO" << endl;
    cout << string(46, '=') << endl;

    // Mostrar el total que debe pagar el cliente
    cout << left << setw(30) << "Total a pagar:"
         << "L " << total << endl;

    cout << string(46, '-') << endl;
    cout << "\nIngrese 0 para cancelar el pago." << endl;

    while (true)
    {
        // Solicitar el monto entregado por el cliente
        montoRecibido = leerMonto("Monto recibido: L ");

        // Permitir cancelar el pago
        if (montoRecibido == 0)
        {
            cout << "\nPago cancelado." << endl;
            return false;
        }

        // Verificar si el dinero recibido es suficiente
        if (montoRecibido < total)
        {
            cout << "\nMonto insuficiente." << endl;
            cout << "Faltan: L "
                 << redondearMoneda(total - montoRecibido)
                 << endl;

            continue;
        }

        // Calcular el cambio del cliente
        cambio = redondearMoneda(montoRecibido - total);

        cout << "\n"
             << string(46, '-') << endl;

        // Mostrar el resumen del pago
        cout << left << setw(30) << "Total a pagar:"
             << "L " << total << endl;

        cout << left << setw(30) << "Monto recibido:"
             << "L " << montoRecibido << endl;

        cout << left << setw(30) << "Cambio:"
             << "L " << cambio << endl;

        cout << string(46, '=') << endl;

        cout << "\nPago realizado correctamente." << endl;

        // Indicar que el pago fue exitoso
        return true;
    }
}

// ================= PAGO POR TRANSFERENCIA =================

// Funcion para procesar pagos mediante transferencia
bool pagarTransferencia(double total, string &referencia, string &bancoOrigen, string &bancoDestino)
{
    double montoTransferido;
    double comision = 0;
    double totalTransferencia;

    // Reiniciar los datos de la transferencia
    referencia = "";
    bancoOrigen = "";
    bancoDestino = "";

    limpiarPantalla();

    // Seleccionar el banco de origen
    bancoOrigen = seleccionarBanco("BANCO DE ORIGEN");

    // Verificar si se cancelo la seleccion
    if (bancoOrigen.empty())
    {
        cout << "\nPago cancelado." << endl;
        return false;
    }

    limpiarPantalla();

    // Seleccionar el banco de destino
    bancoDestino = seleccionarBanco("BANCO DE DESTINO");

    // Verificar si se cancelo la seleccion
    if (bancoDestino.empty())
    {
        cout << "\nPago cancelado." << endl;
        return false;
    }

    // Aplicar comision si los bancos son diferentes
    if (bancoOrigen != bancoDestino)
    {
        comision = COMISION_ACH;
    }

    // Calcular el total incluyendo la comision
    totalTransferencia = redondearMoneda(total + comision);

    limpiarPantalla();

    cout << string(50, '=') << endl;
    cout << "           PAGO POR TRANSFERENCIA" << endl;
    cout << string(50, '=') << endl;

    // Mostrar los bancos seleccionados
    cout << left << setw(30) << "Banco de origen:"
         << bancoOrigen << endl;

    cout << left << setw(30) << "Banco de destino:"
         << bancoDestino << endl;

    cout << string(50, '-') << endl;

    // Mostrar el total de la compra
    cout << left << setw(30) << "Total de la compra:"
         << "L " << total << endl;

    // Mostrar la comision solamente si aplica
    if (comision > 0)
    {
        cout << left << setw(30) << "Comision ACH:"
             << "L " << comision << endl;
    }

    // Mostrar el total incluyendo la comision
    cout << left << setw(30) << "Total a pagar:"
         << "L " << totalTransferencia << endl;

    cout << string(50, '-') << endl;

    cout << "\nIngrese 0 para cancelar el pago." << endl;

    while (true)
    {
        // Solicitar el monto del pago simulado
        montoTransferido = leerMonto("Monto transferido: L ");

        // Permitir cancelar el pago
        if (montoTransferido == 0)
        {
            cout << "\nPago cancelado." << endl;
            return false;
        }

        // Verificar si el monto es insuficiente
        if (montoTransferido < totalTransferencia)
        {
            cout << "\nMonto insuficiente." << endl;

            cout << "Faltan: L "
                 << redondearMoneda(
                        totalTransferencia - montoTransferido)
                 << endl;

            continue;
        }

        // Verificar si el monto supera el total
        if (montoTransferido > totalTransferencia)
        {
            cout << "\nDebe ingresar el monto exacto." << endl;
            continue;
        }

        // Finalizar el ciclo si el monto es correcto
        break;
    }

    // Solicitar la referencia de la transferencia
    referencia = leerReferencia();

    limpiarPantalla();

    // Mostrar el resumen de la transferencia
    cout << string(50, '=') << endl;
    cout << "          RESUMEN DE TRANSFERENCIA" << endl;
    cout << string(50, '=') << endl;

    cout << left << setw(30) << "Banco de origen:"
         << bancoOrigen << endl;

    cout << left << setw(30) << "Banco de destino:"
         << bancoDestino << endl;

    cout << left << setw(30) << "Referencia:"
         << referencia << endl;

    cout << string(50, '-') << endl;

    cout << left << setw(30) << "Total de la compra:"
         << "L " << total << endl;

    // Mostrar comision solamente si aplica
    if (comision > 0)
    {
        cout << left << setw(30) << "Comision ACH:"
             << "L " << comision << endl;
    }

    cout << left << setw(30) << "Total pagado:"
         << "L " << montoTransferido << endl;

    cout << string(50, '=') << endl;

    cout << "\nTransferencia registrada correctamente." << endl;

    // Indicar que el pago simulado fue exitoso
    return true;
}

// ================= PAGO CON TARJETA =================

// Funcion para procesar pagos simulados con tarjeta
bool pagarTarjeta(double total, string &banco, string &ultimosDigitos, int &cuotas, double &recargo)
{
    // Vectores para almacenar las opciones de financiamiento
    vector<int> opcionesCuotas = {1, 3, 6, 12};

    vector<double> porcentajesRecargo = {
        0.00, 0.03, 0.06, 0.12};

    int opcion;
    int confirmacion;
    double totalTarjeta;
    double montoCuota;
    double ultimaCuota;

    // Reiniciar los datos del pago
    banco = "";
    ultimosDigitos = "";
    cuotas = 0;
    recargo = 0;

    limpiarPantalla();

    // Seleccionar el banco de la tarjeta
    banco = seleccionarBanco("BANCO DE LA TARJETA");

    // Verificar si se cancelo la seleccion
    if (banco.empty())
    {
        cout << "\nPago cancelado." << endl;
        return false;
    }

    limpiarPantalla();

    cout << string(50, '=') << endl;
    cout << "          PAGO CON TARJETA DE CREDITO" << endl;
    cout << string(50, '=') << endl;

    cout << "Banco: " << banco << endl;
    cout << "Total de la compra: L " << total << endl;

    cout << string(50, '-') << endl;

    // Mostrar las opciones de cuotas
    for (size_t i = 0; i < opcionesCuotas.size(); i++)
    {
        cout << i + 1 << ". "
             << opcionesCuotas[i] << " cuota(s)"
             << " - Recargo: "
             << porcentajesRecargo[i] * 100
             << "%" << endl;
    }

    cout << "0. Cancelar" << endl;

    // Solicitar y validar la opcion
    opcion = leerEntero("Seleccione una opcion: ", 0, 4);

    // Cancelar el pago
    if (opcion == 0)
    {
        cout << "\nPago cancelado." << endl;
        return false;
    }

    // Obtener la cantidad de cuotas seleccionada
    cuotas = opcionesCuotas[opcion - 1];

    // Calcular el recargo correspondiente
    recargo = redondearMoneda(
        total * porcentajesRecargo[opcion - 1]);

    // Calcular el total incluyendo el recargo
    totalTarjeta = redondearMoneda(total + recargo);

    // Calcular el monto de cada cuota
    montoCuota = redondearMoneda(totalTarjeta / cuotas);

    // Ajustar la ultima cuota por diferencias de redondeo
    ultimaCuota = redondearMoneda(
        totalTarjeta - montoCuota * (cuotas - 1));

    limpiarPantalla();

    cout << string(50, '=') << endl;
    cout << "            RESUMEN DEL PAGO" << endl;
    cout << string(50, '=') << endl;

    cout << left << setw(30) << "Banco:"
         << banco << endl;

    cout << left << setw(30) << "Total de la compra:"
         << "L " << total << endl;

    // Mostrar el recargo solamente si aplica
    if (recargo > 0)
    {
        cout << left << setw(30) << "Recargo:"
             << "L " << recargo << endl;
    }

    cout << left << setw(30) << "Total a pagar:"
         << "L " << totalTarjeta << endl;

    cout << left << setw(30) << "Cantidad de cuotas:"
         << cuotas << endl;

    cout << left << setw(30) << "Monto por cuota:"
         << "L " << montoCuota << endl;

    // Mostrar la ultima cuota si existe diferencia
    if (ultimaCuota != montoCuota)
    {
        cout << left << setw(30) << "Ultima cuota:"
             << "L " << ultimaCuota << endl;
    }

    cout << string(50, '=') << endl;

    // Solicitar confirmacion del pago
    cout << "\nDesea confirmar el pago?" << endl;
    cout << "1. Si" << endl;
    cout << "2. No" << endl;

    confirmacion = leerEntero("Seleccione una opcion: ", 1, 2);

    if (confirmacion == 2)
    {
        cout << "\nPago cancelado." << endl;
        return false;
    }

    // Solicitar el numero ficticio de la tarjeta
    ultimosDigitos = leerTarjeta();

    if (ultimosDigitos.empty())
    {
        cout << "\nPago cancelado." << endl;
        return false;
    }

    // Mostrar la tarjeta de forma protegida
    cout << "\nTarjeta: **** **** **** "
         << ultimosDigitos << endl;

    cout << "Pago simulado realizado correctamente." << endl;

    return true;
}

// ================= MENU DE METODOS DE PAGO =================

// Funcion para seleccionar el metodo de pago y recuperar sus datos
bool menuMetodosPago(double total, int &metodoPago, double &montoRecibido, double &cambio, string &referencia, string &bancoOrigen, string &bancoDestino, string &bancoTarjeta, string &ultimosDigitos, int &cuotas, double &recargo, double &comisionACH, double &totalPagado)
{
    int opcion;

    do
    {
        // Reiniciar los datos para evitar conservar pagos cancelados
        metodoPago = 0;
        montoRecibido = 0;
        cambio = 0;
        referencia = "";
        bancoOrigen = "";
        bancoDestino = "";
        bancoTarjeta = "";
        ultimosDigitos = "";
        cuotas = 0;
        recargo = 0;
        comisionACH = 0;
        totalPagado = 0;

        limpiarPantalla();

        cout << string(46, '=') << endl;
        cout << "            METODOS DE PAGO" << endl;
        cout << string(46, '=') << endl;

        cout << "Total a pagar: L " << total << endl;
        cout << string(46, '-') << endl;

        cout << "1. Efectivo (2% de descuento)" << endl;
        cout << "2. Transferencia bancaria" << endl;
        cout << "3. Tarjeta de credito" << endl;
        cout << "4. Regresar a la prefactura" << endl;

        cout << string(46, '=') << endl;

        // Solicitar y validar el metodo de pago
        opcion = leerEntero("Seleccione una opcion: ", 1, 4);

        switch (opcion)
        {
        case 1:
        {
            // Calcular el descuento financiero
            double descuentoFinanciero =
                calcularDescuentoFinanciero(total, 1);

            // Calcular el nuevo total a pagar
            double totalEfectivo = redondearMoneda(
                total - descuentoFinanciero);

            // Procesar el pago aplicando el descuento
            if (pagarEfectivo(totalEfectivo, montoRecibido, cambio))
            {
                metodoPago = 1;
                totalPagado = totalEfectivo;

                return true;
            }

            pausarPantalla();

            break;
        }

        case 2:

            // Procesar el pago por transferencia
            if (pagarTransferencia(total, referencia,
                                   bancoOrigen, bancoDestino))
            {
                metodoPago = 2;

                // Obtener la comision ACH aplicada
                if (bancoOrigen != bancoDestino)
                {
                    comisionACH = COMISION_ACH;
                }

                // Calcular el total pagado con la comision
                totalPagado = redondearMoneda(
                    total + comisionACH);

                return true;
            }

            pausarPantalla();
            break;

        case 3:

            // Procesar el pago con tarjeta
            if (pagarTarjeta(total, bancoTarjeta,
                             ultimosDigitos, cuotas, recargo))
            {
                metodoPago = 3;

                // Calcular el total incluyendo el recargo
                totalPagado = redondearMoneda(total + recargo);

                return true;
            }

            pausarPantalla();
            break;

        case 4:

            // Regresar sin realizar el pago
            return false;
        }

    } while (opcion != 4);

    return false;
}

// ================= FACTURA DEFINITIVA =================

// Funcion para mostrar la factura de la venta
void mostrarFactura(vector<vector<int>> &carrito, string nombre, int tipoCliente, char genero, int edad,
                    int puntosCanjeados, int metodoPago, double montoRecibido, double cambio, string referencia, string bancoOrigen,
                    string bancoDestino, string bancoTarjeta, string ultimosDigitos, int cuotas, double recargo, double comisionACH, double totalPagado)
{
    limpiarPantalla();

    // Encabezado de la factura
    cout << string(88, '=') << endl;
    cout << "                            PUMA TECH STORE" << endl;
    cout << "                             FACTURA DE VENTA" << endl;
    cout << string(88, '=') << endl;

    // Mostrar el numero correlativo
    cout << "Factura No.: "
         << right << setfill('0')
         << setw(6) << numeroFactura
         << setfill(' ') << left << endl;

    // Mostrar los datos del cliente
    cout << "Cliente: " << nombre << endl;

    // Vector con los tipos de clientes
    vector<string> tiposClientes = {
        "Estudiante", "Profesional", "Corporativo"};

    cout << "Tipo de cliente: "
         << tiposClientes[tipoCliente - 1] << endl;

    // Mostrar el detalle de la factura y recuperar el total
    double totalVenta = mostrarPrefactura(
        carrito, tipoCliente, genero, edad,
        puntosCanjeados, true);

    // Calcular el descuento financiero aplicado
    double descuentoFinanciero =
        calcularDescuentoFinanciero(totalVenta, metodoPago);

    // Mostrar los datos correspondientes al pago
    cout << "\n"
         << string(46, '=') << endl;
    cout << "              INFORMACION DEL PAGO" << endl;
    cout << string(46, '=') << endl;

    switch (metodoPago)
    {
    case 1:

        // Pago en efectivo
        cout << "Metodo de pago: Efectivo" << endl;

        // Mostrar el descuento financiero solamente si aplica
        if (descuentoFinanciero > 0)
        {
            cout << "Descuento financiero (2%): L "
                 << descuentoFinanciero << endl;
        }

        cout << "Monto recibido: L " << montoRecibido << endl;
        cout << "Cambio: L " << cambio << endl;

        break;

    case 2:

        // Pago por transferencia bancaria
        cout << "Metodo de pago: Transferencia" << endl;
        cout << "Referencia: " << referencia << endl;
        cout << "Banco origen: " << bancoOrigen << endl;
        cout << "Banco destino: " << bancoDestino << endl;

        // Mostrar la comision solamente si aplica
        if (comisionACH > 0)
        {
            cout << "Comision ACH: L " << comisionACH << endl;
        }

        break;

    case 3:

        // Pago mediante tarjeta
        cout << "Metodo de pago: Tarjeta de credito" << endl;
        cout << "Banco: " << bancoTarjeta << endl;
        cout << "Tarjeta: **** **** **** "
             << ultimosDigitos << endl;

        cout << "Cuotas: " << cuotas << endl;

        // Mostrar el recargo solamente si aplica
        if (recargo > 0)
        {
            cout << "Recargo: L " << recargo << endl;
        }

        // Calcular el monto por cuota
        if (cuotas > 1)
        {
            double montoCuota =
                redondearMoneda(totalPagado / cuotas);

            double ultimaCuota = redondearMoneda(
                totalPagado - montoCuota * (cuotas - 1));

            cout << "Monto por cuota: L "
                 << montoCuota << endl;

            if (ultimaCuota != montoCuota)
            {
                cout << "Ultima cuota: L "
                     << ultimaCuota << endl;
            }
        }

        break;
    }

    // Mostrar el total final incluyendo cargos financieros
    cout << string(46, '-') << endl;

    cout << left << setw(30) << "Total final en lempiras:"
         << "L " << totalPagado << endl;

    cout << left << setw(30) << "Total final en dolares:"
         << "$ " << convertirDolares(totalPagado) << endl;

    cout << string(46, '=') << endl;
    cout << "       GRACIAS POR SU COMPRA" << endl;
    cout << string(46, '=') << endl;
}

// ================= REGISTRO DE VENTAS =================

// Funcion para almacenar la informacion de cada venta
void registrarVenta(vector<vector<int>> &carrito, int tipoCliente, char genero, int edad,
                    int puntosCanjeados, int metodoPago, double total, double recargo, double comisionACH, double totalPagado)
{
    // Vector para almacenar los descuentos promocionales
    vector<double> descuentosPromocionales;

    // Obtener los calculos centralizados de la compra
    vector<double> resumen = calcularResumenCompra(
        carrito, tipoCliente, genero, edad,
        puntosCanjeados, descuentosPromocionales);

    // Recuperar los valores necesarios para registrar la venta
    double subtotal = resumen[0];
    double descuentoMonto = resumen[3];
    double descuentoCategorias = resumen[4];
    double descuentoCanje = resumen[5];
    double impuesto = resumen[7];
    int puntosGenerados = int(resumen[9]);
    double totalDescuentos = resumen[10];

    // Calcular el descuento financiero aplicado en la venta
    double descuentosFinancieros =
        calcularDescuentoFinanciero(total, metodoPago);

    // ================= INGRESOS Y DESCUENTOS POR PRODUCTO =================

    // Acumular los descuentos que se aplican a toda la compra
    double descuentoGeneral = descuentoMonto + descuentoCategorias + descuentoCanje;

    // Variable para controlar la distribucion de los descuentos
    double descuentoDistribuido = 0;

    // Recorrer los productos vendidos
    for (size_t i = 0; i < carrito.size(); i++)
    {
        // Obtener la posicion y cantidad del producto
        int posicion = carrito[i][0];
        int cantidad = carrito[i][1];

        // Calcular el importe original del producto
        double importe = precios[posicion] * cantidad;

        // Calcular el descuento correspondiente al cliente
        double descuentoCliente = importe *
                                  calcularDescuentoProducto(posicion, tipoCliente, genero, edad);

        // Obtener el descuento promocional del producto
        double descuentoPromocion =
            descuentosPromocionales[posicion];

        // Calcular la proporcion del producto en la compra
        double proporcion = importe / subtotal;

        // Distribuir los descuentos generales
        double descuentoProporcional = redondearMoneda(
            descuentoGeneral * proporcion);

        // Ajustar el ultimo producto por diferencias de redondeo
        if (i + 1 == carrito.size())
        {
            descuentoProporcional = redondearMoneda(
                descuentoGeneral - descuentoDistribuido);
        }

        // Acumular los descuentos distribuidos
        descuentoDistribuido += descuentoProporcional;

        // Calcular el descuento total del producto
        double descuentoProducto = redondearMoneda(
            descuentoCliente + descuentoPromocion + descuentoProporcional);

        // Calcular el ingreso neto del producto sin ISV
        double ingresoProducto = redondearMoneda(
            importe - descuentoProducto);

        // Actualizar el vector de descuentos acumulados
        descuentosProductos[posicion] = redondearMoneda(
            descuentosProductos[posicion] + descuentoProducto);

        // Actualizar el vector de ingresos acumulados
        ingresosProductos[posicion] = redondearMoneda(
            ingresosProductos[posicion] + ingresoProducto);
    }

    // Agregar una nueva fila a la matriz de ventas
    registroVentas.push_back({double(numeroFactura), double(metodoPago), subtotal, redondearMoneda(totalDescuentos), impuesto,
                              total, double(puntosGenerados), double(puntosCanjeados), recargo, comisionACH, descuentosFinancieros, totalPagado});
}

// ================= MENU DE COMPRAS =================

// Funcion para administrar las compras del cliente
void menuCompras(vector<vector<int>> &carrito, int tipoCliente, char genero, int edad, string &nombre, bool &clienteRegistrado)
{
    int opcion;

    do
    {
        // Limpiar pantalla
        limpiarPantalla();
        // Mostrar las opciones del menu
        cout << "\n========================================" << endl;
        cout << "            MENU DE COMPRAS" << endl;
        cout << "========================================" << endl;
        cout << "1. Agregar productos" << endl;
        cout << "2. Modificar cantidades" << endl;
        cout << "3. Eliminar productos" << endl;
        cout << "4. Consultar carrito y prefactura" << endl;
        cout << "5. Facturar compra" << endl;
        cout << "6. Regresar" << endl;
        cout << "========================================" << endl;

        // Solicitar y validar la opcion
        opcion = leerEntero("Seleccione una opcion: ", 1, 6);

        // Ejecutar la opcion seleccionada
        switch (opcion)
        {
        case 1:

            // Agregar productos al carrito
            limpiarPantalla();
            agregarProductos(carrito);

            break;

        case 2:

            // Modificar cantidades de los productos
            limpiarPantalla();
            modificarCantidad(carrito);
            pausarPantalla();

            break;

        case 3:

            // Eliminar un producto del carrito
            limpiarPantalla();
            eliminarProducto(carrito);
            pausarPantalla();

            break;

        case 4:

            // Consultar el carrito y resumen de compra
            limpiarPantalla();
            mostrarPrefactura(carrito, tipoCliente, genero, edad);
            pausarPantalla();

            break;

        case 5:
        {
            limpiarPantalla();

            // Verificar que existan productos en el carrito
            if (carrito.empty())
            {
                cout << "\nEl carrito esta vacio." << endl;
                pausarPantalla();
                break;
            }

            // Mostrar la prefactura antes del canje
            mostrarPrefactura(carrito, tipoCliente, genero, edad);

            // Calcular los puntos generados
            int puntosGenerados = calcularPuntos(carrito);

            // Seleccionar el canje de puntos
            int puntosCanjeados = seleccionarCanje(puntosGenerados);

            while (true)
            {
                limpiarPantalla();

                // Mostrar la prefactura y obtener el total
                double total = mostrarPrefactura(
                    carrito, tipoCliente, genero, edad, puntosCanjeados);

                // Solicitar confirmacion de la compra
                cout << "\nDesea continuar con el pago?" << endl;
                cout << "1. Si" << endl;
                cout << "2. No" << endl;

                int confirmacion = leerEntero(
                    "Seleccione una opcion: ", 1, 2);

                // Regresar al menu de compras
                if (confirmacion == 2)
                {
                    break;
                }

                // Variables para almacenar los datos del pago
                int metodoPago = 0;

                double montoRecibido = 0;
                double cambio = 0;

                string referencia;
                string bancoOrigen;
                string bancoDestino;

                string bancoTarjeta;
                string ultimosDigitos;

                int cuotas = 0;

                double recargo = 0;
                double comisionACH = 0;
                double totalPagado = 0;

                // Procesar el pago y recuperar todos sus datos
                bool pagoExitoso = menuMetodosPago(
                    total,
                    metodoPago,
                    montoRecibido,
                    cambio,
                    referencia,
                    bancoOrigen,
                    bancoDestino,
                    bancoTarjeta,
                    ultimosDigitos,
                    cuotas,
                    recargo,
                    comisionACH,
                    totalPagado);

                // Verificar si el pago fue exitoso
                if (pagoExitoso)
                {
                    // Generar la factura definitiva
                    mostrarFactura(
                        carrito,
                        nombre,
                        tipoCliente,
                        genero,
                        edad,
                        puntosCanjeados,
                        metodoPago,
                        montoRecibido,
                        cambio,
                        referencia,
                        bancoOrigen,
                        bancoDestino,
                        bancoTarjeta,
                        ultimosDigitos,
                        cuotas,
                        recargo,
                        comisionACH,
                        totalPagado);
                    // Registrar la venta en la matriz
                    registrarVenta(
                        carrito,
                        tipoCliente,
                        genero,
                        edad,
                        puntosCanjeados,
                        metodoPago,
                        total,
                        recargo,
                        comisionACH,
                        totalPagado);
                    // Actualizar el inventario despues de confirmar la venta
                    for (size_t i = 0; i < carrito.size(); i++)
                    {
                        int posicion = carrito[i][0];
                        int cantidad = carrito[i][1];

                        // Descontar las unidades compradas
                        inventario[posicion] -= cantidad;

                        // Acumular las unidades vendidas
                        unidadesVendidas[posicion] += cantidad;
                    }

                    // Incrementar el numero de factura
                    numeroFactura++;

                    // Vaciar el carrito despues de facturar
                    while (!carrito.empty())
                    {
                        carrito.pop_back();
                    }

                    // Finalizar la compra del cliente actual
                    clienteRegistrado = false;
                    nombre = "";

                    pausarPantalla();

                    // Regresar al menu de clientes
                    return;
                }

                // Si no se realizo el pago, volver a la prefactura
            }

            break;
        }

        case 6:

            // Regresar al menu de clientes
            break;
        }

    } while (opcion != 6);
}

// ================= MENU DE CLIENTES =================

// Funcion para administrar las opciones del cliente
void menuClientes(string &nombre, int &tipoCliente, char &genero, int &edad, bool &clienteRegistrado, vector<vector<int>> &carrito)
{
    int opcion;

    do
    {
        // Limpiar la pantalla antes de mostrar el menu principal
        limpiarPantalla();

        cout << "\n========================================" << endl;
        cout << "            MENU DE CLIENTES" << endl;
        cout << "========================================" << endl;

        // Mostrar el nombre del cliente si esta registrado
        if (clienteRegistrado)
        {
            cout << "Cliente: " << nombre << endl;
            cout << "----------------------------------------" << endl;
        }

        cout << "1. Registrar cliente" << endl;
        cout << "2. Consultar catalogo" << endl;
        cout << "3. Comprar" << endl;
        cout << "4. Cancelar compra" << endl;
        cout << "5. Regresar" << endl;
        cout << "========================================" << endl;

        // Solicitar y validar la opcion
        opcion = leerEntero("Seleccione una opcion: ", 1, 5);

        switch (opcion)
        {
        case 1:

            // Evitar reemplazar al cliente durante una compra
            if (clienteRegistrado)
            {
                cout << "\nYa existe un cliente registrado." << endl;
            }
            else
            {
                limpiarPantalla();
                registrarCliente(nombre, tipoCliente, genero, edad);

                // Indicar que el cliente esta registrado
                clienteRegistrado = true;
            }
            // Pausar la pantalla para que el usuario lea el mensaje
            pausarPantalla();
            break;

        case 2:

            // Mostrar el menu de categorias
            menuCatalogo();

            break;

        case 3:

            // Verificar que exista un cliente registrado
            if (!clienteRegistrado)
            {
                cout << "\nPrimero debe registrar al cliente." << endl;
                pausarPantalla();
            }
            else
            {
                // Acceder al menu de compras
                menuCompras(carrito, tipoCliente, genero, edad,
                            nombre, clienteRegistrado);

                // Verificar si el cliente finalizo su compra
                if (!clienteRegistrado)
                {
                    limpiarPantalla();

                    cout << string(46, '=') << endl;
                    cout << "              VENTA FINALIZADA" << endl;
                    cout << string(46, '=') << endl;

                    cout << "Ventas realizadas: "
                         << registroVentas.size() << endl;

                    cout << string(46, '-') << endl;

                    // Preguntar si desea ingresar otro cliente
                    if (leerConfirmacion(
                            "Desea ingresar otro cliente? (S/N): "))
                    {
                        limpiarPantalla();

                        // Registrar los datos del nuevo cliente
                        registrarCliente(nombre, tipoCliente,
                                         genero, edad);

                        // Indicar que existe un nuevo cliente
                        clienteRegistrado = true;

                        pausarPantalla();
                    }
                    else
                    {
                        // Regresar al menu principal
                        return;
                    }
                }
            }

            break;

        case 4:

            limpiarPantalla();

            // Verificar si existe un cliente registrado
            if (!clienteRegistrado)
            {
                cout << "\nNo existe una compra activa." << endl;
                pausarPantalla();
                break;
            }

            cout << string(46, '=') << endl;
            cout << "             CANCELAR COMPRA" << endl;
            cout << string(46, '=') << endl;

            cout << "Cliente: " << nombre << endl;
            cout << "Productos en carrito: "
                 << carrito.size() << endl;

            cout << "\nSe eliminaran los productos del carrito." << endl;
            cout << "No se generara ninguna factura." << endl;

            // Solicitar confirmacion antes de cancelar
            if (leerConfirmacion(
                    "\nDesea cancelar la compra? (S/N): "))
            {
                // Vaciar completamente el carrito
                while (!carrito.empty())
                {
                    carrito.pop_back();
                }

                // Reiniciar los datos del cliente
                nombre = "";
                tipoCliente = 0;
                genero = ' ';
                edad = 0;
                clienteRegistrado = false;

                cout << "\nCompra cancelada correctamente." << endl;
                cout << "Puede registrar un nuevo cliente." << endl;
            }
            else
            {
                // Conservar los datos y productos del cliente
                cout << "\nLa compra se mantiene activa." << endl;
            }

            pausarPantalla();

            break;

        case 5:

            // Regresar al menu principal
            break;
        }
    } while (opcion != 5);
}

// ================= ORDENAMIENTO BURBUJA =================

// Funcion para ordenar las posiciones de los productos
vector<int> ordenarInventario(int criterio)
{
    // Vector auxiliar con las posiciones originales
    vector<int> posiciones(TOTAL_PRODUCTOS);

    // Llenar el vector con las posiciones de los productos
    for (int i = 0; i < TOTAL_PRODUCTOS; i++)
    {
        posiciones[i] = i;
    }

    // Si se selecciona el inventario general, no ordenar
    if (criterio == 1)
    {
        return posiciones;
    }

    // Metodo de ordenamiento burbuja
    for (int i = 0; i < TOTAL_PRODUCTOS - 1; i++)
    {
        // Recorrer las posiciones que faltan por ordenar
        for (int j = 0; j < TOTAL_PRODUCTOS - i - 1; j++)
        {
            // Obtener las posiciones de los productos
            int posicionActual = posiciones[j];
            int posicionSiguiente = posiciones[j + 1];

            // Variable para determinar si se debe intercambiar
            bool intercambiar = false;

            // Ordenar unidades vendidas de mayor a menor
            if (criterio == 2)
            {
                intercambiar =
                    unidadesVendidas[posicionActual] <
                    unidadesVendidas[posicionSiguiente];
            }

            // Ordenar existencias de menor a mayor
            else if (criterio == 3)
            {
                intercambiar =
                    inventario[posicionActual] >
                    inventario[posicionSiguiente];
            }

            // Ordenar alfabeticamente los productos
            else if (criterio == 4)
            {
                intercambiar =
                    productos[posicionActual] >
                    productos[posicionSiguiente];
            }

            // Intercambiar las posiciones cuando corresponda
            if (intercambiar)
            {
                int auxiliar = posiciones[j];

                posiciones[j] = posiciones[j + 1];

                posiciones[j + 1] = auxiliar;
            }
        }
    }

    // Retornar las posiciones ordenadas
    return posiciones;
}

// ================= INVENTARIO DE PRODUCTOS =================

// Funcion para consultar el estado actual del inventario
void mostrarInventario(int criterio = 1)
{
    int totalInicial = 0;
    int totalVendidas = 0;
    int totalDisponibles = 0;
    // Obtener las posiciones ordenadas de los productos
    vector<int> posiciones = ordenarInventario(criterio);

    cout << "\n"
         << string(86, '=') << endl;
    cout << "                         INVENTARIO DE PRODUCTOS" << endl;
    cout << string(86, '=') << endl;

    // Encabezados de la tabla
    cout << left
         << setw(8) << "Codigo"
         << setw(25) << "Producto"
         << setw(15) << "Categoria"
         << setw(12) << "Inicial"
         << setw(12) << "Vendidas"
         << setw(14) << "Disponible"
         << endl;

    cout << string(86, '-') << endl;

    // Recorrer los productos segun el orden seleccionado
    for (int j = 0; j < TOTAL_PRODUCTOS; j++)
    {
        // Obtener la posicion original del producto
        int i = posiciones[j];
        // Recuperar la cantidad inicial del producto
        int cantidadInicial = inventario[i] + unidadesVendidas[i];

        // Mostrar la informacion del producto
        cout << left
             << setw(8) << codigos[i]
             << setw(25) << productos[i]
             << setw(15) << categorias[i]
             << setw(12) << cantidadInicial
             << setw(12) << unidadesVendidas[i];

        // Verificar si el producto esta agotado
        if (inventario[i] == 0)
        {
            cout << setw(14) << "Agotado" << endl;
        }
        else
        {
            cout << setw(14) << inventario[i] << endl;
        }

        // Acumular las cantidades del inventario
        totalInicial += cantidadInicial;
        totalVendidas += unidadesVendidas[i];
        totalDisponibles += inventario[i];
    }

    cout << string(86, '=') << endl;

    // Mostrar el resumen general del inventario
    cout << "\nRESUMEN DEL INVENTARIO" << endl;
    cout << string(46, '-') << endl;

    cout << left << setw(35) << "Unidades iniciales:"
         << totalInicial << endl;

    cout << left << setw(35) << "Unidades vendidas:"
         << totalVendidas << endl;

    cout << left << setw(35) << "Unidades disponibles:"
         << totalDisponibles << endl;

    cout << string(46, '=') << endl;
}

// ================= MENU DE INVENTARIO =================

// Funcion para consultar y ordenar el inventario
void menuInventario()
{
    int opcion;

    do
    {
        limpiarPantalla();

        cout << string(55, '=') << endl;
        cout << "                MENU DE INVENTARIO" << endl;
        cout << string(55, '=') << endl;

        cout << "1. Consultar inventario general" << endl;
        cout << "2. Ordenar por unidades vendidas" << endl;
        cout << "3. Ordenar por existencias" << endl;
        cout << "4. Ordenar alfabeticamente" << endl;
        cout << "5. Regresar" << endl;

        cout << string(55, '=') << endl;

        // Solicitar y validar la opcion
        opcion = leerEntero("Seleccione una opcion: ", 1, 5);

        // Regresar al menu de empleados
        if (opcion == 5)
        {
            return;
        }

        limpiarPantalla();

        // Mostrar el inventario segun el criterio seleccionado
        mostrarInventario(opcion);

        pausarPantalla();

    } while (opcion != 5);
}

// ================= INDICADORES POR PRODUCTO =================

// Funcion para buscar y mostrar el mayor o menor indicador
void mostrarIndicadorProducto(
    ostream &salida,
    vector<vector<double>> &indicadores,
    int columna, bool mayor,
    string titulo, bool monetario)
{
    // Tomar el primer producto como referencia
    double valorEncontrado = indicadores[0][columna];

    // Recorrer la matriz para buscar el valor
    for (int i = 1; i < TOTAL_PRODUCTOS; i++)
    {
        // Buscar el mayor valor
        if (mayor && indicadores[i][columna] > valorEncontrado)
        {
            valorEncontrado = indicadores[i][columna];
        }

        // Buscar el menor valor
        else if (!mayor &&
                 indicadores[i][columna] < valorEncontrado)
        {
            valorEncontrado = indicadores[i][columna];
        }
    }

    // Mostrar el titulo del indicador
    salida << "\n"
           << titulo << endl;

    // Recorrer nuevamente para mostrar los resultados
    for (int i = 0; i < TOTAL_PRODUCTOS; i++)
    {
        // Mostrar todos los productos que coincidan
        if (indicadores[i][columna] == valorEncontrado)
        {
            salida << "   " << productos[i] << ": ";

            // Mostrar valores monetarios
            if (monetario)
            {
                salida << "L " << fixed << setprecision(2)
                       << valorEncontrado << endl;
            }
            else
            {
                // Mostrar cantidades enteras
                salida << int(valorEncontrado)
                       << " unidades" << endl;
            }
        }
    }
}

// Funcion para mostrar las estadisticas de productos por bloques
void mostrarEstadisticasProductos(ostream &salida, int bloque)
{
    // Matriz de indicadores por producto
    vector<vector<double>> indicadoresProductos(
        TOTAL_PRODUCTOS, vector<double>(4, 0));

    // Llenar la matriz de indicadores
    for (int i = 0; i < TOTAL_PRODUCTOS; i++)
    {
        indicadoresProductos[i][0] = unidadesVendidas[i];
        indicadoresProductos[i][1] = ingresosProductos[i];
        indicadoresProductos[i][2] = descuentosProductos[i];
        indicadoresProductos[i][3] = inventario[i];
    }

    // Primer bloque de indicadores
    if (bloque == 1)
    {
        if (registroVentas.empty())
        {
            salida << "\n1. Producto mas vendido" << endl;
            salida << "   No existen ventas." << endl;

            salida << "\n2. Producto menos vendido" << endl;
            salida << "   No existen ventas." << endl;
        }
        else
        {
            mostrarIndicadorProducto(
                salida, indicadoresProductos, 0, true,
                "1. Producto mas vendido", false);

            mostrarIndicadorProducto(
                salida, indicadoresProductos, 0, false,
                "2. Producto menos vendido", false);
        }
    }

    // Segundo bloque de indicadores
    else if (bloque == 2)
    {
        if (registroVentas.empty())
        {
            salida << "\n8. Producto con mayor ingreso" << endl;
            salida << "   No existen ventas." << endl;

            salida << "\n9. Producto con mayor descuento acumulado" << endl;
            salida << "   No existen ventas." << endl;
        }
        else
        {
            mostrarIndicadorProducto(
                salida, indicadoresProductos, 1, true,
                "8. Producto con mayor ingreso", true);

            mostrarIndicadorProducto(
                salida, indicadoresProductos, 2, true,
                "9. Producto con mayor descuento acumulado", true);
        }

        // Mostrar el inventario incluso si no existen ventas
        mostrarIndicadorProducto(
            salida, indicadoresProductos, 3, false,
            "10. Producto con menor inventario restante", false);
    }
}

// ================= ESTADISTICAS POR CATEGORIA =================

// Funcion para calcular la ganancia bruta por categoria
void mostrarEstadisticasCategorias(ostream &salida)
{
    // Vector con las categorias disponibles
    vector<string> nombresCategorias = {
        "Celulares",
        "Laptops",
        "Tablets",
        "Accesorios"};

    // Vectores para acumular los valores por categoria
    vector<double> ingresosCategorias(4, 0);
    vector<double> costosCategorias(4, 0);
    vector<double> gananciasCategorias(4, 0);

    // Variables para los totales generales
    double totalIngresos = 0;
    double totalCostos = 0;
    double totalGanancias = 0;

    // Recorrer todos los productos
    for (int i = 0; i < TOTAL_PRODUCTOS; i++)
    {
        // Calcular el costo de las unidades vendidas
        double costoProducto =
            costos[i] * unidadesVendidas[i];

        // Buscar la categoria correspondiente
        for (int j = 0; j < 4; j++)
        {
            if (categorias[i] == nombresCategorias[j])
            {
                // Acumular los ingresos netos
                ingresosCategorias[j] += ingresosProductos[i];

                // Acumular los costos de adquisicion
                costosCategorias[j] += costoProducto;

                break;
            }
        }
    }

    // Calcular las ganancias por categoria
    for (int i = 0; i < 4; i++)
    {
        gananciasCategorias[i] = redondearMoneda(
            ingresosCategorias[i] - costosCategorias[i]);
    }

    // Mostrar el encabezado
    salida << "\n3. Ganancia bruta por categoria" << endl;
    salida << string(80, '-') << endl;

    salida << fixed << setprecision(2);

    // Encabezados de la tabla
    salida << left
           << setw(20) << "Categoria"
           << setw(20) << "Ingresos (L)"
           << setw(20) << "Costos (L)"
           << setw(20) << "Ganancia (L)"
           << endl;

    salida << string(80, '-') << endl;

    // Mostrar la informacion de cada categoria
    for (int i = 0; i < 4; i++)
    {
        salida << left
               << setw(20) << nombresCategorias[i]
               << setw(20) << ingresosCategorias[i]
               << setw(20) << costosCategorias[i]
               << setw(20) << gananciasCategorias[i]
               << endl;

        // Acumular los totales generales
        totalIngresos += ingresosCategorias[i];
        totalCostos += costosCategorias[i];
        totalGanancias += gananciasCategorias[i];
    }

    salida << string(80, '-') << endl;

    // Mostrar los totales generales
    salida << left
           << setw(20) << "TOTAL"
           << setw(20) << totalIngresos
           << setw(20) << totalCostos
           << setw(20) << totalGanancias
           << endl;

    salida << string(80, '=') << endl;

    salida << "Nota: Costos de adquisicion simulados." << endl;
}

// ================= ESTADISTICAS DE VENTAS =================

// Funcion para calcular los indicadores generales de ventas
void mostrarEstadisticasVentas(ostream &salida)
{
    // Variables para acumular los valores monetarios
    double totalDescuentos = 0;
    double totalISV = 0;
    double totalVendido = 0;
    double totalRecargos = 0;
    double totalComisionesACH = 0;
    double totalDescuentosFinancieros = 0;
    double totalPagado = 0;

    // Variables para acumular los puntos
    int totalPuntosGenerados = 0;
    int totalPuntosCanjeados = 0;

    // Vector para contar las veces que se utiliza cada metodo
    vector<int> cantidadPagos(3, 0);

    // Vector con los nombres de los metodos de pago
    vector<string> metodosPago = {
        "Efectivo",
        "Transferencia bancaria",
        "Tarjeta de credito"};

    // Recorrer todas las ventas almacenadas en la matriz
    for (size_t i = 0; i < registroVentas.size(); i++)
    {
        // Acumular los valores de cada factura
        totalDescuentos += registroVentas[i][3];
        totalISV += registroVentas[i][4];
        totalVendido += registroVentas[i][5];

        // Acumular los puntos
        totalPuntosGenerados += int(registroVentas[i][6]);
        totalPuntosCanjeados += int(registroVentas[i][7]);

        // Acumular los cargos y descuentos financieros
        totalRecargos += registroVentas[i][8];
        totalComisionesACH += registroVentas[i][9];
        totalDescuentosFinancieros += registroVentas[i][10];

        // Acumular el total pagado por los clientes
        totalPagado += registroVentas[i][11];

        // Obtener el metodo de pago utilizado
        int metodo = int(registroVentas[i][1]);

        // Incrementar el contador del metodo correspondiente
        if (metodo >= 1 && metodo <= 3)
        {
            cantidadPagos[metodo - 1]++;
        }
    }

    // Establecer el formato monetario
    salida << fixed << setprecision(2);

    // Mostrar los descuentos acumulados
    salida << "\n4. Total de descuentos" << endl;
    salida << "   L " << totalDescuentos << endl;

    // Mostrar el impuesto acumulado
    salida << "\n5. Total ISV" << endl;
    salida << "   L " << totalISV << endl;

    // Mostrar las ventas en ambas monedas
    salida << "\n6. Total vendido" << endl;
    salida << "   L " << totalVendido << endl;
    salida << "   $ " << convertirDolares(totalVendido) << endl;

    // Mostrar el metodo de pago mas utilizado
    salida << "\n7. Metodo de pago mas utilizado" << endl;

    if (registroVentas.empty())
    {
        salida << "   No existen pagos registrados." << endl;
    }
    else
    {
        // Tomar el primer metodo como referencia
        int mayorCantidad = cantidadPagos[0];

        // Buscar la mayor cantidad de pagos
        for (int i = 1; i < 3; i++)
        {
            if (cantidadPagos[i] > mayorCantidad)
            {
                mayorCantidad = cantidadPagos[i];
            }
        }

        // Mostrar todos los metodos empatados
        for (int i = 0; i < 3; i++)
        {
            if (cantidadPagos[i] == mayorCantidad)
            {
                salida << "   " << metodosPago[i]
                       << ": " << cantidadPagos[i]
                       << " pago(s)" << endl;
            }
        }
    }

    // Mostrar los indicadores 8, 9 y 10
    mostrarEstadisticasProductos(salida, 2);

    // Mostrar los puntos generados
    salida << "\n11. Total de puntos generados" << endl;
    salida << "   " << totalPuntosGenerados
           << " puntos" << endl;

    // Mostrar los puntos canjeados
    salida << "\n12. Total de puntos canjeados" << endl;
    salida << "   " << totalPuntosCanjeados
           << " puntos" << endl;

    // Mostrar los recargos de tarjetas
    salida << "\n13. Total recargos por tarjeta" << endl;
    salida << "   L " << totalRecargos << endl;

    // Mostrar los descuentos financieros
    salida << "\n14. Total descuentos financieros" << endl;
    salida << "   L " << totalDescuentosFinancieros << endl;

    // Mostrar informacion adicional
    salida << "\n"
           << string(60, '-') << endl;
    salida << "INFORMACION ADICIONAL" << endl;
    salida << string(60, '-') << endl;

    salida << "\nComisiones ACH acumuladas:" << endl;
    salida << "   L " << totalComisionesACH << endl;

    salida << "\nTotal pagado por los clientes:" << endl;
    salida << "   L " << totalPagado << endl;
    salida << "   $ " << convertirDolares(totalPagado) << endl;

    // Mostrar la cantidad de pagos por cada metodo
    salida << "\nDISTRIBUCION DE METODOS DE PAGO" << endl;

    for (int i = 0; i < 3; i++)
    {
        salida << left << setw(30) << metodosPago[i]
               << cantidadPagos[i] << " pago(s)" << endl;
    }
}

// ================= ESTADISTICAS GENERALES =================

// Funcion principal del modulo de estadisticas
void mostrarEstadisticas(ostream &salida)
{
    salida << "\n"
           << string(60, '=') << endl;
    salida << "                ESTADISTICAS DEL DIA" << endl;
    salida << string(60, '=') << endl;

    // Mostrar la cantidad de ventas realizadas
    salida << "Facturas generadas: "
           << registroVentas.size() << endl;

    salida << string(60, '-') << endl;

    // Mostrar los indicadores 1 y 2
    mostrarEstadisticasProductos(salida, 1);

    // Mostrar el indicador 3
    mostrarEstadisticasCategorias(salida);

    // Mostrar los indicadores del 4 al 14
    mostrarEstadisticasVentas(salida);

    salida << "\n"
           << string(60, '=') << endl;
}

// ================= EXPORTACION DE ESTADISTICAS =================

// Funcion para exportar las estadisticas a un archivo TXT
void exportarEstadisticas()
{
    // Nombre del archivo que se generara
    string nombreArchivo = "Estadisticas_Puma_Tech_Store.txt";

    // Crear y abrir el archivo
    ofstream archivo(nombreArchivo);

    // Verificar que el archivo se haya creado correctamente
    if (!archivo.is_open())
    {
        cout << "\nError: No se pudo crear el archivo." << endl;
        return;
    }

    // Escribir el encabezado del reporte
    archivo << string(60, '=') << endl;
    archivo << "                    PUMA TECH STORE 2.0" << endl;
    archivo << "                  REPORTE GENERAL DE VENTAS" << endl;
    archivo << string(60, '=') << endl;

    // Obtener la fecha actual
    time_t tiempoActual = time(0);
    tm *fecha = localtime(&tiempoActual);

    // Escribir la fecha en el archivo
    archivo << "Fecha: "
            << setfill('0')
            << setw(2) << fecha->tm_mday << "/"
            << setw(2) << fecha->tm_mon + 1 << "/"
            << fecha->tm_year + 1900
            << setfill(' ') << endl;

    // Reutilizar la funcion de estadisticas
    mostrarEstadisticas(archivo);

    // Cerrar el archivo
    archivo.close();

    // Verificar que la escritura haya sido exitosa
    if (archivo.fail())
    {
        cout << "\nError al guardar las estadisticas." << endl;
        return;
    }

    // Mostrar confirmacion de la exportacion
    cout << "\nEstadisticas exportadas correctamente." << endl;

    cout << "Archivo generado: "
         << nombreArchivo << endl;
}

// ================= MENU DE EMPLEADOS =================

// Funcion para administrar las opciones de los empleados
void menuEmpleados()
{
    int opcion;

    do
    {
        // Limpiar pantall
        limpiarPantalla();

        cout << "\n========================================" << endl;
        cout << "            MENU DE EMPLEADOS" << endl;
        cout << "========================================" << endl;
        cout << "1. Consultar catalogo" << endl;
        cout << "2. Consultar inventario" << endl;
        cout << "3. Estadisticas de ventas" << endl;
        cout << "4. Exportar estadisticas TXT" << endl;
        cout << "5. Regresar" << endl;
        cout << "========================================" << endl;

        // Solicitar y validar la opcion
        opcion = leerEntero("Seleccione una opcion: ", 1, 5);

        switch (opcion)
        {
        case 1:

            // Mostrar el menu de categorias
            menuCatalogo();

            break;

        case 2:

            // Acceder al menu de inventario
            menuInventario();

            break;

        case 3:

            // Consultar las estadisticas del dia
            limpiarPantalla();
            mostrarEstadisticas(cout);
            pausarPantalla();

            break;

        case 4:

            // Exportar las estadisticas a un archivo TXT
            limpiarPantalla();
            exportarEstadisticas();
            pausarPantalla();

            break;
        case 5:

            // Regresar al menu principal
            break;
        }

    } while (opcion != 5);
}

// ================= MENU PRINCIPAL =================

int main()
{
    // Mostrar los valores monetarios con dos decimales
    cout << fixed << setprecision(2);

    // Variables para almacenar los datos del cliente
    string nombre;
    int tipoCliente = 0;
    char genero = ' ';
    int edad = 0;

    // Variable para controlar el registro del cliente
    bool clienteRegistrado = false;

    // Matriz para almacenar las compras del cliente
    vector<vector<int>> carrito;

    // Variable para controlar el menu principal
    int opcion;

    do
    {
        // Limpiar la pantalla antes de mostrar el menu principal
        limpiarPantalla();
        cout << "\n========================================" << endl;
        cout << "            PUMA TECH STORE" << endl;
        cout << "========================================" << endl;

        // Mostrar el dia y la fecha actual
        mostrarFecha();
        cout << string(40, '-') << endl;

        cout << "1. Clientes" << endl;
        cout << "2. Empleados" << endl;
        cout << "3. Salir del sistema" << endl;
        cout << "========================================" << endl;

        // Solicitar y validar la opcion
        opcion = leerEntero("Seleccione una opcion: ", 1, 3);

        switch (opcion)
        {
        case 1:

            // Acceder al menu de clientes
            menuClientes(nombre, tipoCliente, genero,
                         edad, clienteRegistrado, carrito);
            break;

        case 2:

            // Acceder al menu de empleados
            menuEmpleados();
            break;

        case 3:

            // Finalizar la ejecucion del programa
            cout << "\nGracias por utilizar PUMA TECH STORE." << endl;
            break;
        }

    } while (opcion != 3);

    return 0;
}