#include <iostream> // Entrada y salida de datos (cin y cout)
#include <string>   // Manejo de cadenas de texto
#include <iomanip>  // Formato de tablas y numeros decimales
#include <cctype>   // Validacion y conversion de caracteres
#include <vector>   // Manejo de arreglos dinamicos
#include <ctime>    // Obtencion de la fecha del sistema
#include <fstream>  // Creacion y escritura de archivos TXT
#include <cstdlib>  // Ejecucion de comandos del sistema

// Permite utilizar cin, cout, string y otros elementos
// de la biblioteca estandar sin escribir std::.
using namespace std;

const int MAX_CLIENTES = 100;
const int NUM_PRODUCTOS = 4;

// --- VECTORES DE INVENTARIO ---
string prodNombres[NUM_PRODUCTOS] = {"Martillo", "Destornillador", "Pala", "Cinta metrica"};
double prodPrecios[NUM_PRODUCTOS] = {50.00, 40.00, 100.00, 30.00};
int prodStock[NUM_PRODUCTOS] = {150, 200, 80, 120};

// --- VECTORES DE CLIENTES ---
string cliNombres[MAX_CLIENTES];
int cliEdades[MAX_CLIENTES];
char cliSexos[MAX_CLIENTES];
string cliTipos[MAX_CLIENTES];
string cliMetodosPago[MAX_CLIENTES];
bool cliPagoEfectivo[MAX_CLIENTES];
bool cliComproProd[MAX_CLIENTES][NUM_PRODUCTOS];

int totalClientes = 0;

// --- VECTORES DEL CARRITO ACTUAL ---
int carritoCant[NUM_PRODUCTOS] = {0, 0, 0, 0};

// Vector dinamico que almacena las posiciones
// de los productos agregados al carrito.
vector<int> carritoProductos;

// Almacena el dia seleccionado para calcular los descuentos.
// El valor 0 indica que no se ha seleccionado ningun dia.
int diaCompra = 0;

// Almacena la posicion del cliente asociado a la compra.
// El valor -1 indica que no hay un cliente seleccionado.
int clienteCompra = -1;

// --- FUNCIONES AUXILIARES DE VALIDACION ---
bool esNombreValido(const string &texto)
{
    if (texto.empty())
        return false;
    bool tieneLetra = false;
    for (size_t i = 0; i < texto.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (isdigit(c))
        {
            return false; // Si pone numeros, formato invalido
        }
        if (isalpha(c))
        {
            tieneLetra = true;
        }
        else if (c != ' ')
        {
            return false;
        }
    }
    return tieneLetra;
}

bool esEnteroValido(const string &texto, int &numero)
{
    if (texto.empty())
        return false;
    size_t inicio = 0;
    if (texto[0] == '-')
    {
        if (texto.length() == 1)
            return false;
        inicio = 1;
    }
    for (size_t i = inicio; i < texto.length(); i++)
    {
        if (!isdigit(static_cast<unsigned char>(texto[i])))
        {
            return false;
        }
    }
    try
    {
        long long val = stoll(texto);
        if (val < -2000000000LL || val > 2000000000LL)
            return false;
        numero = static_cast<int>(val);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool esDoubleValido(const string &texto, double &numero)
{
    if (texto.empty())
        return false;
    bool puntoVisto = false;
    bool digitoVisto = false;
    size_t inicio = 0;
    if (texto[0] == '-')
    {
        inicio = 1;
    }
    for (size_t i = inicio; i < texto.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (isdigit(c))
        {
            digitoVisto = true;
        }
        else if (c == '.' && !puntoVisto)
        {
            puntoVisto = true;
        }
        else
        {
            return false;
        }
    }
    if (!digitoVisto)
        return false;
    try
    {
        numero = stod(texto);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

string definirTipoCliente(int cantidadTotal)
{
    if (cantidadTotal >= 1 && cantidadTotal <= 5)
    {
        return "Detalle";
    }
    else if (cantidadTotal >= 6 && cantidadTotal <= 12)
    {
        return "Mayorista";
    }
    else if (cantidadTotal >= 13)
    {
        return "Empresa";
    }
    return "Sin definir";
}

int totalProductosCarrito()
{
    int suma = 0;
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        suma += carritoCant[i];
    }
    return suma;
}

double subtotalCarrito()
{
    double sub = 0.0;
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        sub += carritoCant[i] * prodPrecios[i];
    }
    return sub;
}

// --- LIMPIAR CARRITO DE COMPRA ---
// Restablece las cantidades y elimina todos los
// elementos del vector despues de finalizar la compra.

void limpiarCarrito()
{
    // Recorre el arreglo de cantidades de los productos.
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        // Restablece la cantidad de cada producto a cero.
        carritoCant[i] = 0;
    }

    // clear elimina todos los elementos del vector dinamico.
    carritoProductos.clear();
}

// --- MODULO 1: CLIENTES ---
void registrarCliente()
{
    if (totalClientes >= MAX_CLIENTES)
    {
        cout << "\nLimite de clientes registrados alcanzado.\n";
        return;
    }

    string nombre;
    while (true)
    {
        cout << "\nIngrese el nombre completo del cliente: ";
        getline(cin, nombre);
        if (!esNombreValido(nombre))
        {
            cout << "ERROR FORMATO INVALIDO\n";
        }
        else
        {
            break;
        }
    }

    string entradaEdad;
    int edad = 0;
    while (true)
    {
        cout << "Ingrese la edad del cliente (18 a 100): ";
        getline(cin, entradaEdad);
        if (!esEnteroValido(entradaEdad, edad))
        {
            cout << "FORMATO INVALIDO\n";
        }
        else if (edad < 18 || edad > 100)
        {
            cout << "EDAD INCORRECTA\n";
        }
        else
        {
            break;
        }
    }

    string entradaSexo;
    char sexo = ' ';
    while (true)
    {
        cout << "Ingrese el sexo del cliente (M o F): ";
        getline(cin, entradaSexo);
        if (entradaSexo.length() == 1)
        {
            char c = static_cast<char>(toupper(static_cast<unsigned char>(entradaSexo[0])));
            if (c == 'M' || c == 'F')
            {
                sexo = c;
                break;
            }
        }
        cout << "M o F\n";
    }

    cliNombres[totalClientes] = nombre;
    cliEdades[totalClientes] = edad;
    cliSexos[totalClientes] = sexo;
    cliTipos[totalClientes] = "Pendiente (se define al comprar)";
    cliMetodosPago[totalClientes] = "Ninguno";
    cliPagoEfectivo[totalClientes] = false;
    for (int j = 0; j < NUM_PRODUCTOS; j++)
    {
        cliComproProd[totalClientes][j] = false;
    }
    totalClientes++;

    cout << "\nCliente registrado con exito.\n";
}

// --- METODO DE BUSQUEDA LINEAL ---
// Recorre los clientes uno por uno para encontrar
// coincidencias con el nombre ingresado.

void buscarCliente()
{
    // Verifica si existen clientes registrados.
    if (totalClientes == 0)
    {
        cout << "\nNo hay clientes registrados.\n";
        return;
    }

    string buscado;

    // Solicita el nombre completo o una parte del nombre.
    cout << "\nIngrese el nombre o parte del nombre a buscar: ";
    getline(cin, buscado);

    // Valida que el nombre no este vacio ni contenga numeros.
    if (!esNombreValido(buscado))
    {
        cout << "\nFORMATO INVALIDO\n";
        return;
    }

    // Convierte el texto buscado a minusculas.
    for (int i = 0; i < buscado.length(); i++)
    {
        buscado[i] = tolower(static_cast<unsigned char>(buscado[i]));
    }

    // Variable que indica si se encontro alguna coincidencia.
    bool encontrado = false;

    // BUSQUEDA LINEAL:
    // Recorre todos los clientes desde la posicion 0.
    for (int i = 0; i < totalClientes; i++)
    {
        // Copia el nombre para no modificar el registro original.
        string nombre = cliNombres[i];

        // Convierte la copia del nombre a minusculas.
        for (int j = 0; j < nombre.length(); j++)
        {
            nombre[j] = tolower(static_cast<unsigned char>(nombre[j]));
        }

        // find busca una coincidencia dentro del nombre.
        // string::npos indica que no existe coincidencia.
        if (nombre.find(buscado) != string::npos)
        {
            cout << "----------------------------------------\n";
            cout << "ID: " << (i + 1)
                 << " | Nombre: " << cliNombres[i]
                 << " | Edad: " << cliEdades[i]
                 << " | Sexo: " << cliSexos[i]
                 << " | Tipo: " << cliTipos[i] << "\n";

            // Indica que se encontro un cliente.
            encontrado = true;
        }
    }

    // Si se recorrio todo el arreglo sin encontrar coincidencias.
    if (!encontrado)
    {
        cout << "\nNo se encontro ningun cliente con ese criterio.\n";
    }
}
// --- METODO DE ORDENAMIENTO BURBUJA ---
// Ordena alfabeticamente los clientes sin modificar
// sus datos originales ni sus identificadores.

void mostrarClientes()
{
    // Verifica si existen clientes registrados.
    if (totalClientes == 0)
    {
        cout << "\nNo hay clientes registrados.\n";
        return;
    }

    // Vectores dinamicos auxiliares para el ordenamiento.
    // Su tamano aumenta conforme agregamos clientes.
    vector<int> posiciones;
    vector<string> nombresOrden;

    // Recorre todos los clientes registrados.
    for (int i = 0; i < totalClientes; i++)
    {
        // push_back agrega la posicion al final del vector.
        posiciones.push_back(i);

        // Copia el nombre original al vector dinamico.
        nombresOrden.push_back(cliNombres[i]);

        // Convierte el nombre a minusculas para compararlo
        // sin modificar el nombre original del cliente.
        for (int j = 0; j < nombresOrden[i].length(); j++)
        {
            nombresOrden[i][j] = tolower(
                static_cast<unsigned char>(nombresOrden[i][j]));
        }
    }
    // METODO BURBUJA:
    // El ciclo externo controla las pasadas del algoritmo.
    for (int i = 0; i < totalClientes - 1; i++)
    {
        // El ciclo interno compara elementos consecutivos.
        for (int j = 0; j < totalClientes - i - 1; j++)
        {
            // Si el nombre actual es alfabeticamente mayor
            // que el siguiente, se intercambian.
            if (nombresOrden[j] > nombresOrden[j + 1])
            {
                // Intercambio de nombres auxiliares.
                string temporalNombre = nombresOrden[j];
                nombresOrden[j] = nombresOrden[j + 1];
                nombresOrden[j + 1] = temporalNombre;

                // Intercambio de las posiciones correspondientes.
                int temporalPosicion = posiciones[j];
                posiciones[j] = posiciones[j + 1];
                posiciones[j + 1] = temporalPosicion;
            }
        }
    }

    cout << "\n=== LISTA DE CLIENTES REGISTRADOS ===\n";

    // Recorre las posiciones previamente ordenadas.
    for (int i = 0; i < totalClientes; i++)
    {
        // Obtiene la posicion original del cliente.1
        int indice = posiciones[i];

        // Muestra los datos originales en orden alfabetico.
        cout << (indice + 1) << ". " << cliNombres[indice]
             << " | Edad: " << cliEdades[indice]
             << " | Sexo: " << cliSexos[indice]
             << " | Tipo: " << cliTipos[indice] << "\n";
    }
}
void menuClientes()
{
    int op = 0;
    while (true)
    {
        cout << "\n--- MODULO DE CLIENTES ---\n";
        cout << "1. Ingresar cliente\n";
        cout << "2. Buscar cliente\n";
        cout << "3. Mostrar clientes\n";
        cout << "4. Salir al menu principal\n";
        cout << "Seleccione una opcion: ";

        string line;
        getline(cin, line);
        if (!esEnteroValido(line, op))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }
        if (op == 1)
            registrarCliente();
        else if (op == 2)
            buscarCliente();
        else if (op == 3)
            mostrarClientes();
        else if (op == 4)
            break;
        else
            cout << "Opcion no valida.\n";
    }
}

// --- MODULO 2 Y 3: INVENTARIO Y CARRITO ---
// --- MODULO DE INVENTARIO ---
// Muestra las existencias, los productos reservados
// en el carrito y las unidades disponibles para comprar.

void mostrarInventario()
{
    cout << "\n============================= INVENTARIO ================================\n";

    // Encabezados de la tabla.
    // left alinea el texto a la izquierda.
    // setw establece el ancho de cada columna.
    cout << left
         << setw(8) << "No."
         << setw(20) << "Producto"
         << setw(16) << "Precio (L.)"
         << setw(16) << "Existencias"
         << setw(16) << "En carrito"
         << setw(12) << "Disponible" << "\n";

    cout << string(84, '-') << "\n";

    // Recorre todos los productos del inventario.
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        // Calcula las unidades disponibles restando
        // las cantidades reservadas en el carrito.
        int disponible = prodStock[i] - carritoCant[i];

        // Muestra la informacion de cada producto.
        cout << left
             << setw(8) << (i + 1)
             << setw(20) << prodNombres[i]
             << setw(16) << fixed << setprecision(2) << prodPrecios[i]
             << setw(16) << prodStock[i]
             << setw(16) << carritoCant[i]
             << setw(12) << disponible << "\n";
    }

    cout << string(84, '-') << "\n";
}
// --- METODO DE BUSQUEDA BINARIA ---
// Busca un producto por su codigo y retorna
// su posicion dentro del arreglo de inventario.

int buscarProductoBinario(int codigo)
{
    // Define la primera y ultima posicion del arreglo.
    int inicio = 0;
    int fin = NUM_PRODUCTOS - 1;

    // Repite la busqueda mientras existan posiciones por revisar.
    while (inicio <= fin)
    {
        // Calcula la posicion central del arreglo.
        int medio = (inicio + fin) / 2;

        // Los codigos comienzan en 1 y las posiciones en 0.
        int codigoMedio = medio + 1;

        // Verifica si el producto central es el buscado.
        if (codigoMedio == codigo)
        {
            // Retorna la posicion del producto encontrado.
            return medio;
        }

        // Si el codigo buscado es mayor, busca a la derecha.
        else if (codigoMedio < codigo)
        {
            inicio = medio + 1;
        }

        // Si el codigo buscado es menor, busca a la izquierda.
        else
        {
            fin = medio - 1;
        }
    }

    // Retorna -1 si no se encontro el producto.
    return -1;
}

void agregarAlCarrito()
{
    mostrarInventario();
    int numProd = 0;
    while (true)
    {
        cout << "\nIngrese el numero de producto (1-" << NUM_PRODUCTOS << ") o 0 para cancelar: ";
        string line;
        getline(cin, line);
        if (!esEnteroValido(line, numProd))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }
        if (numProd == 0)
            return;
        if (numProd < 1 || numProd > NUM_PRODUCTOS)
        {
            cout << "Producto fuera de rango.\n";
            continue;
        }
        break;
    }

    // Busca la posicion del producto mediante busqueda binaria.
    int idx = buscarProductoBinario(numProd);

    // Verifica si el producto fue encontrado.
    if (idx == -1)
    {
        cout << "\nProducto no encontrado.\n";
        return;
    }
    int maxPosible = prodStock[idx] - carritoCant[idx];
    if (maxPosible <= 0)
    {
        cout << "No hay mas unidades disponibles en inventario para " << prodNombres[idx] << ".\n";
        return;
    }

    int cant = 0;
    while (true)
    {
        cout << "Ingrese cantidad a agregar (0 para no agregar nada, max " << maxPosible << "): ";
        string line;
        getline(cin, line);
        if (!esEnteroValido(line, cant))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }
        if (cant < 0)
        {
            cout << "La cantidad no puede ser negativa.\n";
            continue;
        }
        if (cant == 0)
        {
            cout << "Se ingreso 0: no se agrego ninguna unidad de " << prodNombres[idx] << ".\n";
            return;
        }
        if (cant > maxPosible)
        {
            cout << "Excede la cantidad disponible en inventario (" << maxPosible << " disponibles).\n";
            continue;
        }
        // Verifica si el producto se agrega por primera vez.
        if (carritoCant[idx] == 0)
        {
            // push_back agrega la posicion del producto
            // al final del vector dinamico del carrito.
            carritoProductos.push_back(idx);
        }

        // Acumula las unidades del producto seleccionado.
        carritoCant[idx] += cant;
        cout << "Agregado: " << cant << " x " << prodNombres[idx] << " al carrito.\n";
        break;
    }
}

// --- ELIMINAR PRODUCTOS DEL CARRITO ---
// Utiliza pop_back y erase para eliminar productos
// del vector dinamico y recuperar su disponibilidad.

void eliminarDelCarrito()
{
    // empty verifica si el vector esta vacio.
    if (carritoProductos.empty())
    {
        cout << "\nEl carrito esta vacio.\n";
        return;
    }

    cout << "\n===== ELIMINAR PRODUCTOS =====\n";

    // Recorre el vector dinamico del carrito.
    // size devuelve la cantidad de elementos del vector.
    for (int i = 0; i < carritoProductos.size(); i++)
    {
        // Obtiene la posicion original del producto.
        int indice = carritoProductos[i];

        cout << (indice + 1) << ". "
             << prodNombres[indice]
             << " | Cantidad: " << carritoCant[indice]
             << "\n";
    }

    cout << "0. Regresar\n";

    int opcion;
    int indice;
    string entrada;

    // Solicita el producto que se desea eliminar.
    while (true)
    {
        cout << "\nSeleccione el producto: ";
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }

        // Permite regresar sin modificar el carrito.
        if (opcion == 0)
        {
            return;
        }

        // Utiliza el metodo de busqueda binaria.
        indice = buscarProductoBinario(opcion);

        // Verifica que el producto exista.
        if (indice == -1)
        {
            cout << "Producto no valido.\n";
            continue;
        }

        // Verifica que el producto este en el carrito.
        if (carritoCant[indice] == 0)
        {
            cout << "Este producto no esta en el carrito.\n";
            continue;
        }

        break;
    }

    int cantidad;

    // Solicita la cantidad de unidades a eliminar.
    while (true)
    {
        cout << "\nProducto: " << prodNombres[indice] << "\n";
        cout << "Cantidad en carrito: "
             << carritoCant[indice] << "\n";

        cout << "Cantidad a eliminar (0 para cancelar): ";
        getline(cin, entrada);

        // Valida la cantidad ingresada.
        if (!esEnteroValido(entrada, cantidad))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }

        if (cantidad == 0)
        {
            return;
        }

        // Evita cantidades negativas o superiores
        // a las existentes en el carrito.
        if (cantidad < 0 || cantidad > carritoCant[indice])
        {
            cout << "Cantidad no valida.\n";
            continue;
        }

        // Disminuye las unidades del producto.
        carritoCant[indice] -= cantidad;

        // Si no quedan unidades, elimina el producto
        // completamente del vector dinamico.
        if (carritoCant[indice] == 0)
        {
            // BUSQUEDA LINEAL:
            // Localiza la posicion del producto en el vector.
            for (int i = 0; i < carritoProductos.size(); i++)
            {
                if (carritoProductos[i] == indice)
                {
                    // Verifica si es el ultimo elemento.
                    if (i == carritoProductos.size() - 1)
                    {
                        // Elimina el ultimo elemento del vector.
                        carritoProductos.pop_back();
                    }
                    else
                    {
                        // Elimina el elemento de la posicion i.
                        carritoProductos.erase(
                            carritoProductos.begin() + i);
                    }

                    // Finaliza la busqueda.
                    break;
                }
            }

            cout << "\nProducto eliminado completamente.\n";
        }
        else
        {
            cout << "\nUnidades eliminadas: " << cantidad << "\n";
            cout << "Unidades restantes: "
                 << carritoCant[indice] << "\n";
        }

        break;
    }
}
void verVistaPreviaCarrito()
{
    cout << "\n================ VISTA PREVIA DEL CARRITO ================\n";
    int totalUnd = totalProductosCarrito();
    if (totalUnd == 0)
    {
        cout << "El carrito actualmente esta vacio.\n";
        return;
    }

    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        if (carritoCant[i] > 0)
        {
            double linea = carritoCant[i] * prodPrecios[i];
            cout << "- " << prodNombres[i]
                 << " | Cant: " << carritoCant[i]
                 << " | P/U: L. " << fixed << setprecision(2) << prodPrecios[i]
                 << " | Subtotal: L. " << linea << "\n";
        }
    }

    string tipoEst = definirTipoCliente(totalUnd);
    double sub = subtotalCarrito();
    double descEstPorc = 0.0;
    string motivoEst = "Ninguno";

    // Vista previa de descuentos segun tipo y producto
    if (tipoEst == "Detalle" && carritoCant[3] > 0)
    {
        descEstPorc += 2.0;
        motivoEst = "Descuento Detalle (2% miercoles/viernes con Cinta metrica)";
    }
    else if (tipoEst == "Mayorista" && (carritoCant[0] > 0 || carritoCant[1] > 0))
    {
        descEstPorc += 4.0;
        motivoEst = "Descuento Mayorista (4% sabados/domingos con Martillo o Destornillador)";
    }
    else if (tipoEst == "Empresa")
    {
        motivoEst = "Descuento Empresa (8% lunes con tarjeta VISA - se confirma al facturar)";
    }

    double montoDescEst = sub * (descEstPorc / 100.0);
    double baseImp = sub - montoDescEst;
    if (baseImp < 0.0)
        baseImp = 0.0;
    double isvEst = baseImp * 0.15;
    double totalEst = baseImp + isvEst;
    if (totalEst < 0.0)
        totalEst = 0.0;

    cout << "----------------------------------------------------------\n";
    cout << "Total de unidades: " << totalUnd << " | Tipo estimado: " << tipoEst << "\n";
    cout << "Descuentos aplicados (vista previa): " << motivoEst << "\n";
    cout << "Monto descontado estimado: L. " << fixed << setprecision(2) << montoDescEst << "\n";
    cout << "Subtotal: L. " << sub << "\n";
    cout << "ISV (15%): L. " << isvEst << "\n";
    cout << "Total estimado: L. " << totalEst << "\n";
    cout << "==========================================================\n";
}

// --- SELECCION DEL METODO DE PAGO ---
// Permite seleccionar el metodo de pago antes de facturar.
// Recibe el tipo de cliente para validar el uso de debito.

int seleccionarMetodoPago(string tipoCliente)
{
    int opcionPago;
    string entrada;

    // Repite el menu hasta seleccionar una opcion valida.
    while (true)
    {
        cout << "\n========== METODO DE PAGO ==========\n";
        cout << "1. Efectivo\n";
        cout << "2. Tarjeta de credito VISA\n";
        cout << "3. Tarjeta de credito MASTERCARD\n";
        cout << "4. Tarjeta de debito\n";
        cout << "0. Regresar\n";

        cout << "Seleccione una opcion: ";
        getline(cin, entrada);

        // Valida que la opcion sea un numero entre 0 y 4.
        if (!esEnteroValido(entrada, opcionPago) ||
            opcionPago < 0 || opcionPago > 4)
        {
            cout << "\nFORMATO INVALIDO\n";
            continue;
        }

        // Permite regresar antes de generar la factura.
        if (opcionPago == 0)
        {
            return 0;
        }

        // Valida que solamente los mayoristas
        // puedan utilizar tarjeta de debito.
        if (opcionPago == 4 && tipoCliente != "Mayorista")
        {
            cout << "\nTarjeta de debito exclusiva para mayoristas.\n";
            continue;
        }

        // Retorna el metodo de pago seleccionado.
        return opcionPago;
    }
}

// Recibe el metodo de pago seleccionado en el carrito.
void facturar(int opcionPago)
{
    if (totalClientes == 0)
    {
        cout << "\nERROR: No se puede facturar porque no hay clientes registrados.\n";
        return;
    }
    int cantTotal = totalProductosCarrito();
    if (cantTotal <= 0)
    {
        cout << "\nERROR: Debe seleccionar al menos un producto en el carrito para facturar.\n";
        return;
    }

    // Validar que ningun producto exceda stock
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        if (carritoCant[i] > prodStock[i])
        {
            cout << "\nERROR: La cantidad de " << prodNombres[i] << " excede las existencias.\n";
            return;
        }
    }

    // Utiliza el cliente seleccionado en el modulo de compras.
    int idxCli = clienteCompra;

    // Verifica que el cliente seleccionado sea valido.
    if (idxCli < 0 || idxCli >= totalClientes)
    {
        cout << "\nNo hay un cliente seleccionado.\n";
        return;
    }

    // Utiliza el dia seleccionado al iniciar la compra.
    int dia = diaCompra;

    // Verifica que el dia corresponda a un dia de la semana.
    if (dia < 1 || dia > 7)
    {
        cout << "\nDia de compra invalido.\n";
        return;
    }
    // Tipo de cliente definido por el programa segun cantidad de productos
    string tipoCliente = definirTipoCliente(cantTotal);
    cliTipos[idxCli] = tipoCliente;

    // Identifica el tipo de pago recibido como parametro.
    int opPago = 0;
    string marcaTarjeta = "";

    // Convierte la opcion seleccionada al formato utilizado
    // por las condiciones de descuentos y procesamiento de pagos.
    switch (opcionPago)
    {
    case 1:
        // Pago en efectivo.
        opPago = 1;
        break;

    case 2:
        // Pago con tarjeta de credito VISA.
        opPago = 2;
        marcaTarjeta = "VISA";
        break;

    case 3:
        // Pago con tarjeta de credito MASTERCARD.
        opPago = 2;
        marcaTarjeta = "MASTERCARD";
        break;

    case 4:
        // Pago con tarjeta de debito.
        opPago = 3;
        break;
    }
    // Calculo de descuentos
    double subtotal = subtotalCarrito();
    double totalDescuentoMonto = 0.0;

    // Guardamos detalle de descuentos para mostrar en factura
    string descNombres[5];
    string descMotivos[5];
    double descMontos[5];
    int numDesc = 0;

    // 1. Detalle: 2% miercoles (3) y viernes (5) si incluye Cinta metrica (idx 3) y 1-5 productos
    if (tipoCliente == "Detalle" && (dia == 3 || dia == 5) && carritoCant[3] > 0)
    {
        double m = subtotal * 0.02;
        descNombres[numDesc] = "Descuento Detalle (2%)";
        descMotivos[numDesc] = "Compra Detalle en miercoles/viernes incluyendo Cinta metrica";
        descMontos[numDesc] = m;
        totalDescuentoMonto += m;
        numDesc++;
    }

    // 2. Mayorista: 4% sabados (6) y domingos (7) si compra Martillo (0) o Destornillador (1) y 6-12 productos
    if (tipoCliente == "Mayorista" && (dia == 6 || dia == 7) && (carritoCant[0] > 0 || carritoCant[1] > 0))
    {
        double m = subtotal * 0.04;
        descNombres[numDesc] = "Descuento Mayorista (4%)";
        descMotivos[numDesc] = "Compra Mayorista (6-12 und.) en fin de semana con Martillo o Destornillador";
        descMontos[numDesc] = m;
        totalDescuentoMonto += m;
        numDesc++;
    }

    // 3. Empresa: 8% lunes (1) si compra 13+ productos y paga con tarjeta de credito VISA
    if (tipoCliente == "Empresa" && dia == 1 && opPago == 2 && marcaTarjeta == "VISA")
    {
        double m = subtotal * 0.08;
        descNombres[numDesc] = "Descuento Empresa (8%)";
        descMotivos[numDesc] = "Compra Empresa (13+ und.) el lunes pagando con tarjeta de credito VISA";
        descMontos[numDesc] = m;
        totalDescuentoMonto += m;
        numDesc++;
    }

    // 4. Mayores de 60 anos: +6% adicional en cualquier tipo de compra
    if (cliEdades[idxCli] > 60)
    {
        double m = subtotal * 0.06;
        descNombres[numDesc] = "Descuento Adulto Mayor (6%)";
        descMotivos[numDesc] = "Cliente mayor de 60 anos";
        descMontos[numDesc] = m;
        totalDescuentoMonto += m;
        numDesc++;
    }

    // 5. Mujeres (F) sabados (6) o domingos (7) con pago en efectivo: +6% adicional
    if (cliSexos[idxCli] == 'F' && (dia == 6 || dia == 7) && opPago == 1)
    {
        double m = subtotal * 0.06;
        descNombres[numDesc] = "Descuento Mujer Fin de Semana Efectivo (6%)";
        descMotivos[numDesc] = "Compra realizada por mujer en sabado/domingo con pago en efectivo";
        descMontos[numDesc] = m;
        totalDescuentoMonto += m;
        numDesc++;
    }

    double baseGravable = subtotal - totalDescuentoMonto;
    if (baseGravable < 0.0)
        baseGravable = 0.0;

    double isv = baseGravable * 0.15;
    double totalPagar = baseGravable + isv;
    if (totalPagar < 0.0)
    {
        totalPagar = 0.0;
    }

    // Procesar pago segun tipo
    double montoEntregado = 0.0;
    double cambio = 0.0;

    if (opPago == 1)
    { // Efectivo
        while (true)
        {
            cout << "Total a pagar: L. " << fixed << setprecision(2) << totalPagar << "\n";
            cout << "Ingrese monto en efectivo: L. ";
            string line;
            getline(cin, line);
            if (!esDoubleValido(line, montoEntregado))
            {
                cout << "FORMATO INVALIDO\n";
                continue;
            }
            if (montoEntregado < totalPagar)
            {
                cout << "El monto ingresado es insuficiente o genera cambio negativo. Ingrese un monto mayor o igual al total.\n";
                continue;
            }
            cambio = montoEntregado - totalPagar;
            if (cambio < 0.0)
            {
                cout << "El cambio no puede ser negativo.\n";
                continue;
            }
            break;
        }
        cliMetodosPago[idxCli] = "Efectivo";
        cliPagoEfectivo[idxCli] = true;
    }
    else if (opPago == 2)
    { // Tarjeta de credito
        while (true)
        {
            cout << "Monto exacto a cargar a tarjeta " << marcaTarjeta << ": L. " << fixed << setprecision(2) << totalPagar << "\n";
            cout << "Ingrese el monto exacto de la tarjeta: L. ";
            string line;
            getline(cin, line);
            if (!esDoubleValido(line, montoEntregado))
            {
                cout << "FORMATO INVALIDO\n";
                continue;
            }
            if (montoEntregado != totalPagar)
            {
                cout << "El monto ingresado debe ser EXACTO al total de la factura (L. " << totalPagar << ").\n";
                continue;
            }
            break;
        }
        cliMetodosPago[idxCli] = "Tarjeta de credito (" + marcaTarjeta + ")";
        cliPagoEfectivo[idxCli] = false;
    }
    else
    { // Tarjeta de debito
        while (true)
        {
            cout << "Total a cargar a tarjeta de debito: L. " << fixed << setprecision(2) << totalPagar << "\n";
            cout << "Ingrese el monto: L. ";
            string line;
            getline(cin, line);
            if (!esDoubleValido(line, montoEntregado))
            {
                cout << "FORMATO INVALIDO\n";
                continue;
            }
            if (montoEntregado < totalPagar)
            {
                cout << "Monto insuficiente.\n";
                continue;
            }
            cambio = montoEntregado - totalPagar;
            break;
        }
        cliMetodosPago[idxCli] = "Tarjeta de debito";
        cliPagoEfectivo[idxCli] = false;
    }

    // Actualizar inventario y registro de compras del cliente
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        if (carritoCant[i] > 0)
        {
            prodStock[i] -= carritoCant[i];
            cliComproProd[idxCli][i] = true;
        }
    }

    // --- IMPRESION DE FACTURA ---
    cout << "\n==========================================================\n";
    cout << "              FERRETERIA CONSTRU-PUMA - FACTURA           \n";
    cout << "==========================================================\n";
    cout << "Cliente: " << cliNombres[idxCli] << "\n";
    cout << "Tipo de cliente (definido por cantidad de productos): " << tipoCliente << " (" << cantTotal << " und.)\n";
    cout << "Metodo de pago: " << cliMetodosPago[idxCli] << "\n";
    cout << "----------------------------------------------------------\n";
    cout << "Detalle de productos:\n";
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        if (carritoCant[i] > 0)
        {
            cout << "  - " << prodNombres[i] << " x" << carritoCant[i]
                 << " @ L. " << fixed << setprecision(2) << prodPrecios[i]
                 << " = L. " << (carritoCant[i] * prodPrecios[i]) << "\n";
        }
    }
    cout << "----------------------------------------------------------\n";
    cout << "Descuentos aplicados:\n";
    if (numDesc == 0)
    {
        cout << "  Ninguno aplicado.\n";
    }
    else
    {
        for (int d = 0; d < numDesc; d++)
        {
            cout << "  * " << descNombres[d] << " -> Monto descontado: L. " << fixed << setprecision(2) << descMontos[d] << "\n";
            cout << "    Motivo: " << descMotivos[d] << "\n";
        }
    }
    cout << "----------------------------------------------------------\n";
    cout << "Subtotal:               L. " << fixed << setprecision(2) << subtotal << "\n";
    cout << "Total descuentos:       L. " << fixed << setprecision(2) << totalDescuentoMonto << "\n";
    cout << "ISV (15%):              L. " << fixed << setprecision(2) << isv << "\n";
    cout << "TOTAL DE LA COMPRA:     L. " << fixed << setprecision(2) << totalPagar << "\n";
    if (opPago == 1)
    {
        cout << "Efectivo recibido:      L. " << fixed << setprecision(2) << montoEntregado << "\n";
        cout << "Cambio:                 L. " << fixed << setprecision(2) << cambio << "\n";
    }
    cout << "==========================================================\n";
    cout << "                 GRACIAS POR SU COMPRA                    \n";
    cout << "==========================================================\n";

    limpiarCarrito();
}

// --- MODULO DE REPORTES ---
void menuReportes()
{
    int op = 0;
    while (true)
    {
        cout << "\n--- MODULO DE REPORTES ---\n";
        cout << "1. Listar clientes que han comprado segun tipo de producto\n";
        cout << "2. Mostrar clientes que han pagado en efectivo\n";
        cout << "3. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";

        string line;
        getline(cin, line);
        if (!esEnteroValido(line, op))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }

        if (op == 1)
        {
            cout << "\nSeleccione producto:\n";
            for (int i = 0; i < NUM_PRODUCTOS; i++)
            {
                cout << (i + 1) << ". " << prodNombres[i] << "\n";
            }
            cout << "Opcion: ";
            string pLine;
            getline(cin, pLine);
            int pOp = 0;
            if (!esEnteroValido(pLine, pOp) || pOp < 1 || pOp > NUM_PRODUCTOS)
            {
                cout << "FORMATO INVALIDO\n";
                continue;
            }
            int idxP = pOp - 1;
            cout << "\nClientes que compraron " << prodNombres[idxP] << ":\n";
            bool hay = false;
            for (int c = 0; c < totalClientes; c++)
            {
                if (cliComproProd[c][idxP])
                {
                    cout << "- " << cliNombres[c] << " (" << cliTipos[c] << ")\n";
                    hay = true;
                }
            }
            if (!hay)
                cout << "Ningun cliente ha comprado este producto aun.\n";
        }
        else if (op == 2)
        {
            cout << "\nClientes que han pagado en efectivo:\n";
            bool hay = false;
            for (int c = 0; c < totalClientes; c++)
            {
                if (cliPagoEfectivo[c])
                {
                    cout << "- " << cliNombres[c] << " (" << cliTipos[c] << ")\n";
                    hay = true;
                }
            }
            if (!hay)
                cout << "Ningun cliente ha pagado en efectivo aun.\n";
        }
        else if (op == 3)
        {
            break;
        }
        else
        {
            cout << "Opcion no valida.\n";
        }
    }
}

// ==================================================
// FUNCIONES DE FECHA Y PANTALLA
// ==================================================

// Obtiene la fecha actual del sistema operativo.
string obtenerFecha()
{
    // Obtiene el tiempo actual del sistema.
    time_t ahora = time(0);

    // Convierte el tiempo a una fecha local.
    tm *fecha = localtime(&ahora);

    // Arreglo de caracteres para almacenar la fecha.
    // Se utilizan 11 espacios: 10 caracteres y el terminador.
    char formato[11];

    // Establece el formato dia/mes/anio.
    strftime(formato, sizeof(formato), "%d/%m/%Y", fecha);

    // Retorna la fecha como una cadena de texto.
    return formato;
}

// Convierte el numero seleccionado al nombre del dia.
string nombreDia(int dia)
{
    // Evalua el numero recibido y retorna su dia correspondiente.
    switch (dia)
    {
    case 1:
        return "Lunes";
    case 2:
        return "Martes";
    case 3:
        return "Miercoles";
    case 4:
        return "Jueves";
    case 5:
        return "Viernes";
    case 6:
        return "Sabado";
    case 7:
        return "Domingo";
    default:
        return "Dia invalido";
    }
}

// Permite seleccionar el dia de compra para aplicar descuentos.
int seleccionarDia()
{
    int dia;
    string entrada;

    // Repite el menu hasta que se ingrese un dia valido.
    while (true)
    {
        cout << "\n========== DIA DE COMPRA ==========\n";
        cout << "1. Lunes\n";
        cout << "2. Martes\n";
        cout << "3. Miercoles\n";
        cout << "4. Jueves\n";
        cout << "5. Viernes\n";
        cout << "6. Sabado\n";
        cout << "7. Domingo\n";
        cout << "8. Regresar al menu principal\n";
        cout << "Seleccione el dia: ";

        // Captura la entrada como texto para poder validarla.
        getline(cin, entrada);

        // Verifica que sea un numero entero entre 1 y 8.
        if (!esEnteroValido(entrada, dia) || dia < 1 || dia > 8)
        {
            cout << "\nFORMATO INVALIDO\n";

            // Regresa al inicio del ciclo.
            continue;
        }

        // Retorna el dia seleccionado y termina la funcion.
        return dia;
    }
}

// Limpia la consola para mejorar la presentacion del programa.
void limpiarPantalla()
{
    // Ejecuta el comando de limpieza de pantalla de Windows.
    system("cls");
}

// Detiene temporalmente el programa para leer los resultados.
void pausarPantalla()
{
    string entrada;

    cout << "\nPresione ENTER para continuar...";

    // Espera a que el usuario presione ENTER.
    getline(cin, entrada);
}

// --- SELECCION DEL CLIENTE ---
// Selecciona automaticamente al cliente si solo existe uno.
// Si existen varios, permite seleccionar mediante su ID.

int seleccionarClienteCompra()
{
    // Verifica si existen clientes registrados.
    if (totalClientes == 0)
    {
        return -1;
    }

    // Si solamente existe un cliente, retorna
    // automaticamente la primera posicion del arreglo.
    if (totalClientes == 1)
    {
        return 0;
    }

    // Si existen varios clientes, muestra la lista.
    limpiarPantalla();

    cout << "\n===== SELECCIONAR CLIENTE =====\n";

    // Reutiliza el metodo de ordenamiento burbuja.
    mostrarClientes();

    cout << "\n0. Regresar\n";

    int opcion;
    string entrada;

    // Repite la solicitud hasta ingresar una opcion valida.
    while (true)
    {
        cout << "\nSeleccione el ID del cliente: ";
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }

        // Permite cancelar la seleccion.
        if (opcion == 0)
        {
            return -1;
        }

        // Verifica que el cliente exista.
        if (opcion < 1 || opcion > totalClientes)
        {
            cout << "Cliente no valido.\n";
            continue;
        }

        // Convierte el ID a la posicion del arreglo.
        return opcion - 1;
    }
}

// --- MENU DEL CARRITO DE COMPRA ---
// Permite visualizar la prefactura y decidir
// si se desea facturar o regresar.

// --- MENU DEL CARRITO DE COMPRA ---
// Permite visualizar la prefactura y decidir
// si se desea facturar o regresar.

void menuCarrito()
{
    // Verifica si el vector del carrito esta vacio.
    if (carritoProductos.empty())
    {
        cout << "\nEl carrito esta vacio.\n";
        pausarPantalla();
        return;
    }

    // Determina el tipo de cliente segun las unidades del carrito.
    string tipoCliente = definirTipoCliente(totalProductosCarrito());

    limpiarPantalla();

    // Solicita el metodo de pago antes de mostrar la prefactura.
    int opcionPago = seleccionarMetodoPago(tipoCliente);

    // Si el usuario selecciona 0, regresa al modulo de compras
    // sin eliminar los productos del carrito.
    if (opcionPago == 0)
    {
        return;
    }

    int opcion;
    string entrada;

    // Mantiene activo el menu del carrito.
    while (true)
    {
        limpiarPantalla();

        // Reutiliza la funcion que muestra el detalle
        // de los productos, descuentos e impuestos.
        verVistaPreviaCarrito();

        cout << "\n1. Facturar\n";
        cout << "2. Regresar\n";
        cout << "Seleccione una opcion: ";
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "\nFORMATO INVALIDO\n";
            pausarPantalla();
            continue;
        }

        // Ejecuta la opcion seleccionada.
        switch (opcion)
        {
        case 1:
            // Inicia el proceso de facturacion.
            limpiarPantalla();
            // Envia el metodo de pago seleccionado a facturacion.
            facturar(opcionPago);
            pausarPantalla();

            // Finaliza el menu del carrito.
            return;

        case 2:
            // Regresa sin modificar los productos.
            return;

        default:
            // Controla las opciones no validas.
            cout << "\nOpcion no valida.\n";
            pausarPantalla();
        }
    }
}

// --- MODULO DE COMPRAS ---
// Permite seleccionar el dia de compra, agregar y eliminar
// productos, consultar el carrito y acceder a facturacion.

void menuCompras()
{
    limpiarPantalla();

    // Si no hay un dia seleccionado, solicita uno.
    // El dia se utilizara para calcular los descuentos.
    // Verifica si todavia no se ha seleccionado un dia.
    if (diaCompra == 0)
    {
        // Guarda la opcion seleccionada por el usuario.
        diaCompra = seleccionarDia();

        // Si selecciona 8, cancela la seleccion del dia.
        if (diaCompra == 8)
        {
            // Restablece la variable a su valor inicial.
            diaCompra = 0;

            // Finaliza la funcion menuCompras y regresa
            // automaticamente al menu principal.
            return;
        }
    }

    // Verifica si existen clientes registrados.
    if (totalClientes == 0)
    {
        cout << "\n========================================\n";
        cout << "Debe registrar un cliente para comprar.\n";
        cout << "========================================\n";

        pausarPantalla();
        limpiarPantalla();

        // Redirige al modulo de clientes para registrar uno.
        menuClientes();

        // Verifica nuevamente si se registro algun cliente.
        if (totalClientes == 0)
        {
            // Regresa al menu principal si no se registro ninguno.
            return;
        }
    }

    // Verifica si todavia no existe un cliente asociado a la compra.
    if (clienteCompra == -1)
    {
        // Selecciona automaticamente al cliente si solo existe uno.
        // Si existen varios, solicita seleccionar su ID.
        clienteCompra = seleccionarClienteCompra();

        // Verifica si el usuario cancelo la seleccion.
        if (clienteCompra == -1)
        {
            // Restablece el dia de compra.
            diaCompra = 0;

            // Regresa al menu principal.
            return;
        }
    }
    int opcion;
    string entrada;

    // Mantiene activo el modulo de compras.
    while (true)
    {
        limpiarPantalla();

        cout << "\n========== MODULO DE COMPRAS ==========\n";

        // Muestra la fecha actual del sistema.
        cout << "Fecha: " << obtenerFecha() << "\n";

        // Muestra el dia seleccionado por el usuario.
        cout << "Dia de compra: " << nombreDia(diaCompra) << "\n";
        // Muestra el nombre del cliente asociado a la compra.
        cout << "Cliente: " << cliNombres[clienteCompra] << "\n";
        cout << "----------------------------------------\n";

        cout << "1. Agregar productos\n";
        cout << "2. Eliminar productos\n";
        cout << "3. Carrito de compra\n";
        cout << "4. Regresar al menu principal\n";
        cout << "Seleccione una opcion: ";
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "\nFORMATO INVALIDO\n";
            pausarPantalla();
            continue;
        }

        // Ejecuta la funcion correspondiente a cada opcion.
        switch (opcion)
        {
        case 1:
            // Permite agregar productos al carrito.
            limpiarPantalla();
            agregarAlCarrito();
            pausarPantalla();
            break;

        case 2:
            // Permite eliminar productos del carrito.
            limpiarPantalla();
            eliminarDelCarrito();
            pausarPantalla();
            break;

        case 3:
            // Si la compra fue completada, restablece los datos
            // para poder atender a un nuevo cliente.
            if (carritoProductos.empty())
            {
                diaCompra = 0;
                clienteCompra = -1;
                return;
            }

            // Muestra la prefactura y permite facturar.
            menuCarrito();

            // Si se completo la compra, el carrito queda
            // vacio y se reinicia el dia seleccionado.
            if (carritoProductos.empty())
            {
                diaCompra = 0;
                return;
            }
            break;

        case 4:
            // Si no existen productos en el carrito,
            // restablece el dia y el cliente seleccionado.
            if (carritoProductos.empty())
            {
                diaCompra = 0;
                clienteCompra = -1;
            }

            // Regresa al menu principal.
            return;

        default:
            // Controla las opciones que no existen.
            cout << "\nOpcion no valida.\n";
            pausarPantalla();
        }
    }
}
// ==================================================
// MENU PRINCIPAL
// Punto de inicio del programa que permite acceder
// a los diferentes modulos del sistema.
// ==================================================

int main()
{
    // Variables para almacenar y validar la opcion ingresada.
    int opcion = 0;
    string entrada;

    // Mantiene el programa activo hasta seleccionar Salir.
    while (true)
    {
        // Limpia la pantalla antes de mostrar el menu.
        limpiarPantalla();

        cout << "\n****************************************************\n";
        cout << "     BIENVENIDOS A FERRETERIA CONSTRU PUMA\n";
        cout << "****************************************************\n";

        // Muestra la fecha actual mediante la libreria ctime.
        cout << "Fecha: " << obtenerFecha() << "\n";
        cout << "----------------------------------------------------\n";

        cout << "1. Clientes\n";
        cout << "2. Inventario\n";
        cout << "3. Comprar\n";
        cout << "4. Reportes\n";
        cout << "5. Salir\n";
        cout << "----------------------------------------------------\n";
        cout << "Seleccione una opcion: ";

        // Captura la opcion como una cadena de texto.
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "\nFormato Invalido\n";
            pausarPantalla();

            // Regresa al inicio del ciclo.
            continue;
        }

        // Estructura de seleccion multiple que ejecuta
        // la funcion correspondiente a cada opcion.
        switch (opcion)
        {
        case 1:
            // Permite registrar, buscar y mostrar clientes.
            limpiarPantalla();
            menuClientes();
            break;

        case 2:
            // Reutiliza la funcion que muestra el inventario.
            limpiarPantalla();
            mostrarInventario();
            pausarPantalla();
            break;

        case 3:
            // Accede al modulo de compras.
            menuCompras();
            break;

        case 4:
            // Permite consultar los reportes de compras.
            limpiarPantalla();
            menuReportes();
            break;

        case 5:
            // Finaliza correctamente el programa.
            cout << "\nFeliz dia, regreses pronto!.\n";
            return 0;

        default:
            // Controla las opciones fuera del rango permitido.
            cout << "\nOpcion  invalida.\n";
            pausarPantalla();
        }
    }
}