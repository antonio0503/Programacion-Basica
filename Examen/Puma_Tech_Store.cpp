// PUMA TECH STORE
// Examen primer parcial - Programacion Basica
// Licenciado : Heber De Jesus Aguilera Rivera
// Autor : Kevin Antonio Sanchez Leon - 20231004812
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Variables globales: cantidades del carrito y existencias.
// Desktop/Laptops
int cantidadPCGaming = 0;
int stockPCGaming = 5;
int cantidadASUS = 0;
int stockASUS = 5;
int cantidadMacBook = 0;
int stockMacBook = 3;

// Componentes
int cantidadProcesador = 0;
int stockProcesador = 5;
int cantidadMemoria = 0;
int stockMemoria = 8;
int cantidadSSD = 0;
int stockSSD = 6;

// Telefonos
int cantidadSamsungUltra = 0;
int stockSamsungUltra = 2;
int cantidadIphoneProMax = 0;
int stockIphoneProMax = 2;
int cantidadXiaomiUltra = 0;
int stockXiaomiUltra = 2;

// Audio y Video
int cantidadAudifonosJBL = 0;
int stockAudifonosJBL = 6;
int cantidadMonitorLG = 0;
int stockMonitorLG = 5;
int cantidadParlanteJBL = 0;
int stockParlanteJBL = 3;

// Gaming
int cantidadPlayStation5 = 0;
int stockPlayStation5 = 3;
int cantidadXboxSeriesS = 0;
int stockXboxSeriesS = 3;
int cantidadNintendoSwitch = 0;
int stockNintendoSwitch = 2;

// Redes y Conectividad
int cantidadRouterArcherC6 = 0;
int stockRouterArcherC6 = 5;
int cantidadAdaptadorWiFi = 0;
int stockAdaptadorWiFi = 8;
int cantidadCableRedCAT6 = 0;
int stockCableRedCAT6 = 4;

// Estadisticas de todas las ventas de la sesion.
int numeroFactura = 1;
int unidadesVendidas = 0;
double ventasAcumuladas = 0;

// Prototipos de las funciones.
int leerEntero();
void menuPrincipal();
void menuClientes();
void menuEmpleados();
void menuCatalogo(bool permitirCompra);
void menuDesktopLaptop(bool permitirCompra);
void menuComponentes(bool permitirCompra);
void menuTelefonos(bool permitirCompra);
void menuAudioVideo(bool permitirCompra);
void menuGaming(bool permitirCompra);
void menuRedesConectividad(bool permitirCompra);
void mostrarProducto(string nombre, int precio, int existencias, int &cantidadCarrito, bool permitirCompra);
void menuCarrito();
int mostrarDetalleCompra();
void detalleFactura(string nombre, int cantidad, int precio, int &subtotal);
void mostrarResumen(int subtotal);
void menuModificarCarrito();
void listarProductoCarrito(int id, string nombre, int cantidad);
void modificarProducto(string nombre, int &cantidad, int existencias);
void generarFactura();
void actualizarInventario();
void descontarProducto(int &stock, int cantidad);
void vaciarCarrito();
void consultarInventario();
void mostrarInventario(string nombre, int precio, int inicial, int actual);
void consultarVentas();

int main()
{
    cout << fixed << setprecision(2);
    menuPrincipal();
    return 0;
}

// Valida numeros enteros; devuelve -1 si la entrada es incorrecta.
int leerEntero()
{
    int numero;
    string sobrante;

    // Quita espacios iniciales sin saltarse un Enter vacio.
    while (cin.peek() == ' ' || cin.peek() == '\t')
        cin.get();

    if (cin.peek() == '\n')
    {
        cin.ignore();
        cout << "Entrada vacia. Ingrese un numero." << endl;
        return -1;
    }
    if (cin.eof())
        return -1;

    cin >> numero;
    if (cin.fail())
    {
        cin.clear();
        // Descarta toda la entrada incorrecta hasta el salto de linea.
        getline(cin, sobrante);
        cout << "Entrada invalida. Ingrese un entero." << endl;
        return -1;
    }

    // Descarta el resto de la linea y rechaza casos como 2abc o 2.5.
    getline(cin, sobrante);
    if (sobrante.find_first_not_of(" \t\r") != string::npos)
    {
        cout << "Entrada invalida. Ingrese un entero." << endl;
        return -1;
    }
    return numero;
}
void menuPrincipal()
{
    int opcion;
    do
    {
        cout << "\n========== PUMA TECH STORE ==========" << endl;
        cout << "1. Clientes" << endl;
        cout << "2. Empleados" << endl;
        cout << "3. Salir" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            menuClientes();
            break;
        case 2:
            menuEmpleados();
            break;
        case 3:
            cout << "Gracias por su visita." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 3);
}
void menuClientes()
{
    int opcion;
    do
    {
        cout << "\n========== MENU CLIENTES ==========" << endl;
        cout << "1. Catalogo de productos" << endl;
        cout << "2. Carrito de compras" << endl;
        cout << "3. Regresar" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            menuCatalogo(true);
            break;
        case 2:
            menuCarrito();
            break;
        case 3:
            cout << "Regresando..." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 3);
}
void menuEmpleados()
{
    int opcion;
    do
    {
        cout << "\n========== MENU EMPLEADOS ==========" << endl;
        cout << "1. Consultar catalogo" << endl;
        cout << "2. Consultar inventario" << endl;
        cout << "3. Reporte de ventas" << endl;
        cout << "4. Regresar" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            menuCatalogo(false);
            break;
        case 2:
            consultarInventario();
            break;
        case 3:
            consultarVentas();
            break;
        case 4:
            cout << "Regresando..." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 4);
}
void menuCatalogo(bool permitirCompra)
{
    int opcion;
    do
    {
        cout << "\n========== CATALOGO DE PRODUCTOS ==========" << endl;
        cout << "1. Desktop/Laptops" << endl;
        cout << "2. Componentes" << endl;
        cout << "3. Telefonos" << endl;
        cout << "4. Audio y Video" << endl;
        cout << "5. Gaming" << endl;
        cout << "6. Redes y Conectividad" << endl;
        cout << "7. Regresar" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            menuDesktopLaptop(permitirCompra);
            break;
        case 2:
            menuComponentes(permitirCompra);
            break;
        case 3:
            menuTelefonos(permitirCompra);
            break;
        case 4:
            menuAudioVideo(permitirCompra);
            break;
        case 5:
            menuGaming(permitirCompra);
            break;
        case 6:
            menuRedesConectividad(permitirCompra);
            break;
        case 7:
            cout << "Regresando..." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 7);
}
void menuDesktopLaptop(bool permitirCompra)
{
    int opcion;
    do
    {
        cout << "\n========== DESKTOP/LAPTOPS ==========" << endl;
        cout << "1. PC Desktop Gaming - L 28,500" << endl;
        cout << "2. ASUS TUF Gaming - L 32,900" << endl;
        cout << "3. MacBook Air M2 - L 29,500" << endl;
        cout << "4. Regresar al catalogo" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            mostrarProducto("PC Desktop Gaming", 28500, stockPCGaming, cantidadPCGaming, permitirCompra);
            break;
        case 2:
            mostrarProducto("ASUS TUF Gaming", 32900, stockASUS, cantidadASUS, permitirCompra);
            break;
        case 3:
            mostrarProducto("MacBook Air M2", 29500, stockMacBook, cantidadMacBook, permitirCompra);
            break;
        case 4:
            cout << "Regresando..." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 4);
}
void menuComponentes(bool permitirCompra)
{
    int opcion;
    do
    {
        cout << "\n========== COMPONENTES ==========" << endl;
        cout << "1. Procesador AMD Ryzen 5 5600 - L 3,500" << endl;
        cout << "2. Memoria RAM DDR4 16GB - L 1,200" << endl;
        cout << "3. SSD NVMe 1TB - L 2,200" << endl;
        cout << "4. Regresar al catalogo" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            mostrarProducto("Procesador AMD Ryzen 5 5600", 3500, stockProcesador, cantidadProcesador, permitirCompra);
            break;
        case 2:
            mostrarProducto("Memoria RAM DDR4 16GB", 1200, stockMemoria, cantidadMemoria, permitirCompra);
            break;
        case 3:
            mostrarProducto("SSD NVMe 1TB", 2200, stockSSD, cantidadSSD, permitirCompra);
            break;
        case 4:
            cout << "Regresando..." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 4);
}
void menuTelefonos(bool permitirCompra)
{
    int opcion;
    do
    {
        cout << "\n========== TELEFONOS ==========" << endl;
        cout << "1. Samsung Galaxy S25 Ultra - L 38,500" << endl;
        cout << "2. iPhone 16 Pro Max - L 45,000" << endl;
        cout << "3. Xiaomi 15 Ultra - L 36,000" << endl;
        cout << "4. Regresar al catalogo" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            mostrarProducto("Samsung Galaxy S25 Ultra", 38500, stockSamsungUltra, cantidadSamsungUltra, permitirCompra);
            break;
        case 2:
            mostrarProducto("iPhone 16 Pro Max", 45000, stockIphoneProMax, cantidadIphoneProMax, permitirCompra);
            break;
        case 3:
            mostrarProducto("Xiaomi 15 Ultra", 36000, stockXiaomiUltra, cantidadXiaomiUltra, permitirCompra);
            break;
        case 4:
            cout << "Regresando..." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 4);
}
void menuAudioVideo(bool permitirCompra)
{
    int opcion;
    do
    {
        cout << "\n========== AUDIO Y VIDEO ==========" << endl;
        cout << "1. Audifonos JBL Tune 510BT - L 1,200" << endl;
        cout << "2. Monitor LG 24 pulgadas - L 4,500" << endl;
        cout << "3. Parlante JBL Flip 6 - L 3,500" << endl;
        cout << "4. Regresar al catalogo" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            mostrarProducto("Audifonos JBL Tune 510BT", 1200, stockAudifonosJBL, cantidadAudifonosJBL, permitirCompra);
            break;
        case 2:
            mostrarProducto("Monitor LG 24 pulgadas", 4500, stockMonitorLG, cantidadMonitorLG, permitirCompra);
            break;
        case 3:
            mostrarProducto("Parlante JBL Flip 6", 3500, stockParlanteJBL, cantidadParlanteJBL, permitirCompra);
            break;
        case 4:
            cout << "Regresando..." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 4);
}
void menuGaming(bool permitirCompra)
{
    int opcion;
    do
    {
        cout << "\n========== GAMING ==========" << endl;
        cout << "1. PlayStation 5 Slim - L 14,500" << endl;
        cout << "2. Xbox Series S - L 8,500" << endl;
        cout << "3. Nintendo Switch OLED - L 9,500" << endl;
        cout << "4. Regresar al catalogo" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            mostrarProducto("PlayStation 5 Slim", 14500, stockPlayStation5, cantidadPlayStation5, permitirCompra);
            break;
        case 2:
            mostrarProducto("Xbox Series S", 8500, stockXboxSeriesS, cantidadXboxSeriesS, permitirCompra);
            break;
        case 3:
            mostrarProducto("Nintendo Switch OLED", 9500, stockNintendoSwitch, cantidadNintendoSwitch, permitirCompra);
            break;
        case 4:
            cout << "Regresando..." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 4);
}
void menuRedesConectividad(bool permitirCompra)
{
    int opcion;
    do
    {
        cout << "\n========== REDES Y CONECTIVIDAD ==========" << endl;
        cout << "1. Router TP-Link Archer C6 - L 1,500" << endl;
        cout << "2. Adaptador Wi-Fi USB - L 450" << endl;
        cout << "3. Cable de red CAT6 (rollo) - L 1,200" << endl;
        cout << "4. Regresar al catalogo" << endl;
        cout << "Ingrese una opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;

        switch (opcion)
        {
        case 1:
            mostrarProducto("Router TP-Link Archer C6", 1500, stockRouterArcherC6, cantidadRouterArcherC6, permitirCompra);
            break;
        case 2:
            mostrarProducto("Adaptador Wi-Fi USB", 450, stockAdaptadorWiFi, cantidadAdaptadorWiFi, permitirCompra);
            break;
        case 3:
            mostrarProducto("Cable de red CAT6 (rollo)", 1200, stockCableRedCAT6, cantidadCableRedCAT6, permitirCompra);
            break;
        case 4:
            cout << "Regresando..." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 4);
}
// Recibe la cantidad por referencia para modificar el carrito original.
void mostrarProducto(string nombre, int precio, int existencias, int &cantidadCarrito, bool permitirCompra)
{
    int disponibles = existencias - cantidadCarrito;
    int opcion, cantidad;
    cout << "\nProducto: " << nombre << endl;
    cout << "Precio: L " << precio << endl;
    cout << "Existencias: " << existencias << endl;
    cout << "En carrito: " << cantidadCarrito << endl;
    cout << "Disponibles para agregar: " << disponibles << endl;

    // Los empleados solo consultan; no pueden comprar.
    if (!permitirCompra)
        return;
    if (disponibles <= 0)
    {
        cout << "No hay unidades disponibles." << endl;
        return;
    }
    do
    {
        cout << "1. Agregar al carrito\n2. Regresar\nOpcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;
    } while (opcion != 1 && opcion != 2);
    if (opcion == 2)
        return;

    do
    {
        cout << "Cantidad (0 para cancelar): ";
        cantidad = leerEntero();
        if (cin.eof())
            return;
        if (cantidad < 0 || cantidad > disponibles)
            cout << "Cantidad no valida. Disponibles: " << disponibles << endl;
    } while (cantidad < 0 || cantidad > disponibles);
    if (cantidad > 0)
    {
        cantidadCarrito = cantidadCarrito + cantidad;
        cout << "Producto agregado correctamente." << endl;
    }
}

// Esta misma funcion muestra los productos del carrito y de la factura.
// Retorna el subtotal de todos los productos comprados.
int mostrarDetalleCompra()
{
    int subtotal = 0;
    detalleFactura("PC Desktop Gaming", cantidadPCGaming, 28500, subtotal);
    detalleFactura("ASUS TUF Gaming", cantidadASUS, 32900, subtotal);
    detalleFactura("MacBook Air M2", cantidadMacBook, 29500, subtotal);
    detalleFactura("Procesador AMD Ryzen 5 5600", cantidadProcesador, 3500, subtotal);
    detalleFactura("Memoria RAM DDR4 16GB", cantidadMemoria, 1200, subtotal);
    detalleFactura("SSD NVMe 1TB", cantidadSSD, 2200, subtotal);
    detalleFactura("Samsung Galaxy S25 Ultra", cantidadSamsungUltra, 38500, subtotal);
    detalleFactura("iPhone 16 Pro Max", cantidadIphoneProMax, 45000, subtotal);
    detalleFactura("Xiaomi 15 Ultra", cantidadXiaomiUltra, 36000, subtotal);
    detalleFactura("Audifonos JBL Tune 510BT", cantidadAudifonosJBL, 1200, subtotal);
    detalleFactura("Monitor LG 24 pulgadas", cantidadMonitorLG, 4500, subtotal);
    detalleFactura("Parlante JBL Flip 6", cantidadParlanteJBL, 3500, subtotal);
    detalleFactura("PlayStation 5 Slim", cantidadPlayStation5, 14500, subtotal);
    detalleFactura("Xbox Series S", cantidadXboxSeriesS, 8500, subtotal);
    detalleFactura("Nintendo Switch OLED", cantidadNintendoSwitch, 9500, subtotal);
    detalleFactura("Router TP-Link Archer C6", cantidadRouterArcherC6, 1500, subtotal);
    detalleFactura("Adaptador Wi-Fi USB", cantidadAdaptadorWiFi, 450, subtotal);
    detalleFactura("Cable de red CAT6 (rollo)", cantidadCableRedCAT6, 1200, subtotal);
    return subtotal;
}

// Suma al subtotal recibido por referencia solo productos agregados.
void detalleFactura(string nombre, int cantidad, int precio, int &subtotal)
{
    if (cantidad > 0)
    {
        int importe = cantidad * precio;
        cout << "\nProducto: " << nombre << endl;
        cout << "Cantidad: " << cantidad << endl;
        cout << "Precio unitario: L " << precio << endl;
        cout << "Subtotal: L " << importe << endl;
        subtotal = subtotal + importe;
    }
}

void mostrarResumen(int subtotal)
{
    double impuesto = subtotal * 0.15;
    cout << "\nSubtotal gravado: L " << subtotal << endl;
    cout << "Subtotal exento: L 0.00" << endl;
    cout << "ISV (15%): L " << impuesto << endl;
    cout << "Total a pagar: L " << subtotal + impuesto << endl;
}

void menuCarrito()
{
    int opcion;
    do
    {
        cout << "\n========== CARRITO DE COMPRAS ==========" << endl;
        int subtotal = mostrarDetalleCompra();
        if (subtotal > 0)
        {
            mostrarResumen(subtotal);
            cout << "1. Modificar o eliminar productos" << endl;
            cout << "3. Finalizar compra" << endl;
        }
        else
            cout << "El carrito esta vacio." << endl;
        cout << "2. Regresar al menu de clientes" << endl;
        cout << "Opcion: ";
        opcion = leerEntero();
        if (cin.eof())
            return;
        switch (opcion)
        {
        case 1:
            if (subtotal > 0)
                menuModificarCarrito();
            else
                cout << "El carrito esta vacio." << endl;
            break;
        case 2:
            break;
        case 3:
            if (subtotal > 0)
            {
                generarFactura();
                return;
            }
            cout << "No se puede facturar un carrito vacio." << endl;
            break;
        default:
            cout << "Opcion no valida." << endl;
        }
    } while (opcion != 2);
}

// Muestra solo los productos con cantidades mayores que cero.
void listarProductoCarrito(int id, string nombre, int cantidad)
{
    if (cantidad > 0)
        cout << id << ". " << nombre << " - Cantidad: " << cantidad << endl;
}

void menuModificarCarrito()
{
    cout << "\n========== MODIFICAR CARRITO ==========" << endl;
    listarProductoCarrito(1, "PC Desktop Gaming", cantidadPCGaming);
    listarProductoCarrito(2, "ASUS TUF Gaming", cantidadASUS);
    listarProductoCarrito(3, "MacBook Air M2", cantidadMacBook);
    listarProductoCarrito(4, "Procesador AMD Ryzen 5 5600", cantidadProcesador);
    listarProductoCarrito(5, "Memoria RAM DDR4 16GB", cantidadMemoria);
    listarProductoCarrito(6, "SSD NVMe 1TB", cantidadSSD);
    listarProductoCarrito(7, "Samsung Galaxy S25 Ultra", cantidadSamsungUltra);
    listarProductoCarrito(8, "iPhone 16 Pro Max", cantidadIphoneProMax);
    listarProductoCarrito(9, "Xiaomi 15 Ultra", cantidadXiaomiUltra);
    listarProductoCarrito(10, "Audifonos JBL Tune 510BT", cantidadAudifonosJBL);
    listarProductoCarrito(11, "Monitor LG 24 pulgadas", cantidadMonitorLG);
    listarProductoCarrito(12, "Parlante JBL Flip 6", cantidadParlanteJBL);
    listarProductoCarrito(13, "PlayStation 5 Slim", cantidadPlayStation5);
    listarProductoCarrito(14, "Xbox Series S", cantidadXboxSeriesS);
    listarProductoCarrito(15, "Nintendo Switch OLED", cantidadNintendoSwitch);
    listarProductoCarrito(16, "Router TP-Link Archer C6", cantidadRouterArcherC6);
    listarProductoCarrito(17, "Adaptador Wi-Fi USB", cantidadAdaptadorWiFi);
    listarProductoCarrito(18, "Cable de red CAT6 (rollo)", cantidadCableRedCAT6);
    cout << "0. Cancelar\nSeleccione el producto: ";
    int opcion = leerEntero();
    if (cin.eof())
        return;
    switch (opcion)
    {
    case 0:
        break;
    case 1:
        modificarProducto("PC Desktop Gaming", cantidadPCGaming, stockPCGaming);
        break;
    case 2:
        modificarProducto("ASUS TUF Gaming", cantidadASUS, stockASUS);
        break;
    case 3:
        modificarProducto("MacBook Air M2", cantidadMacBook, stockMacBook);
        break;
    case 4:
        modificarProducto("Procesador AMD Ryzen 5 5600", cantidadProcesador, stockProcesador);
        break;
    case 5:
        modificarProducto("Memoria RAM DDR4 16GB", cantidadMemoria, stockMemoria);
        break;
    case 6:
        modificarProducto("SSD NVMe 1TB", cantidadSSD, stockSSD);
        break;
    case 7:
        modificarProducto("Samsung Galaxy S25 Ultra", cantidadSamsungUltra, stockSamsungUltra);
        break;
    case 8:
        modificarProducto("iPhone 16 Pro Max", cantidadIphoneProMax, stockIphoneProMax);
        break;
    case 9:
        modificarProducto("Xiaomi 15 Ultra", cantidadXiaomiUltra, stockXiaomiUltra);
        break;
    case 10:
        modificarProducto("Audifonos JBL Tune 510BT", cantidadAudifonosJBL, stockAudifonosJBL);
        break;
    case 11:
        modificarProducto("Monitor LG 24 pulgadas", cantidadMonitorLG, stockMonitorLG);
        break;
    case 12:
        modificarProducto("Parlante JBL Flip 6", cantidadParlanteJBL, stockParlanteJBL);
        break;
    case 13:
        modificarProducto("PlayStation 5 Slim", cantidadPlayStation5, stockPlayStation5);
        break;
    case 14:
        modificarProducto("Xbox Series S", cantidadXboxSeriesS, stockXboxSeriesS);
        break;
    case 15:
        modificarProducto("Nintendo Switch OLED", cantidadNintendoSwitch, stockNintendoSwitch);
        break;
    case 16:
        modificarProducto("Router TP-Link Archer C6", cantidadRouterArcherC6, stockRouterArcherC6);
        break;
    case 17:
        modificarProducto("Adaptador Wi-Fi USB", cantidadAdaptadorWiFi, stockAdaptadorWiFi);
        break;
    case 18:
        modificarProducto("Cable de red CAT6 (rollo)", cantidadCableRedCAT6, stockCableRedCAT6);
        break;
    default:
        cout << "Producto invalido." << endl;
    }
}

void modificarProducto(string nombre, int &cantidad, int existencias)
{
    if (cantidad <= 0)
    {
        cout << "El producto no esta en el carrito." << endl;
        return;
    }
    cout << "Producto: " << nombre << endl;
    cout << "Cantidad actual: " << cantidad << endl;
    cout << "Nueva cantidad (0 para eliminar, maximo " << existencias << "): ";
    int nuevaCantidad = leerEntero();
    if (cin.eof())
        return;
    if (nuevaCantidad >= 0 && nuevaCantidad <= existencias)
    {
        cantidad = nuevaCantidad;
        cout << "Cantidad actualizada." << endl;
    }
    else
        cout << "Cantidad invalida. No se realizaron cambios." << endl;
}

void generarFactura()
{
    string nombreCliente;
    do
    {
        cout << "Nombre del cliente: ";
        if (!getline(cin, nombreCliente))
            return;
        if (nombreCliente.find_first_not_of(" \t\r") == string::npos)
            cout << "Ingrese un nombre valido." << endl;
    } while (nombreCliente.find_first_not_of(" \t\r") == string::npos);

    cout << "\n========== FACTURA PUMA TECH STORE ==========" << endl;
    cout << "Numero de factura: " << numeroFactura << endl;
    cout << "Cliente: " << nombreCliente << endl;
    int subtotal = mostrarDetalleCompra();
    mostrarResumen(subtotal);

    // Acumula el total de esta venta, incluido el impuesto.
    ventasAcumuladas = ventasAcumuladas + subtotal + subtotal * 0.15;
    actualizarInventario();
    vaciarCarrito();
    numeroFactura++;
    cout << "Gracias por su compra." << endl;
}

// Descuenta el inventario original y suma las unidades vendidas.
void descontarProducto(int &stock, int cantidad)
{
    stock = stock - cantidad;
    unidadesVendidas = unidadesVendidas + cantidad;
}

void actualizarInventario()
{
    descontarProducto(stockPCGaming, cantidadPCGaming);
    descontarProducto(stockASUS, cantidadASUS);
    descontarProducto(stockMacBook, cantidadMacBook);
    descontarProducto(stockProcesador, cantidadProcesador);
    descontarProducto(stockMemoria, cantidadMemoria);
    descontarProducto(stockSSD, cantidadSSD);
    descontarProducto(stockSamsungUltra, cantidadSamsungUltra);
    descontarProducto(stockIphoneProMax, cantidadIphoneProMax);
    descontarProducto(stockXiaomiUltra, cantidadXiaomiUltra);
    descontarProducto(stockAudifonosJBL, cantidadAudifonosJBL);
    descontarProducto(stockMonitorLG, cantidadMonitorLG);
    descontarProducto(stockParlanteJBL, cantidadParlanteJBL);
    descontarProducto(stockPlayStation5, cantidadPlayStation5);
    descontarProducto(stockXboxSeriesS, cantidadXboxSeriesS);
    descontarProducto(stockNintendoSwitch, cantidadNintendoSwitch);
    descontarProducto(stockRouterArcherC6, cantidadRouterArcherC6);
    descontarProducto(stockAdaptadorWiFi, cantidadAdaptadorWiFi);
    descontarProducto(stockCableRedCAT6, cantidadCableRedCAT6);
}

// Se ejecuta despues de descontar el inventario.
void vaciarCarrito()
{
    cantidadPCGaming = 0;
    cantidadASUS = 0;
    cantidadMacBook = 0;
    cantidadProcesador = 0;
    cantidadMemoria = 0;
    cantidadSSD = 0;
    cantidadSamsungUltra = 0;
    cantidadIphoneProMax = 0;
    cantidadXiaomiUltra = 0;
    cantidadAudifonosJBL = 0;
    cantidadMonitorLG = 0;
    cantidadParlanteJBL = 0;
    cantidadPlayStation5 = 0;
    cantidadXboxSeriesS = 0;
    cantidadNintendoSwitch = 0;
    cantidadRouterArcherC6 = 0;
    cantidadAdaptadorWiFi = 0;
    cantidadCableRedCAT6 = 0;
}

void consultarInventario()
{
    cout << "\n========== CONSULTA DE INVENTARIO ==========" << endl;
    cout << "\n--- Desktop/Laptops ---" << endl;
    mostrarInventario("PC Desktop Gaming", 28500, 5, stockPCGaming);
    mostrarInventario("ASUS TUF Gaming", 32900, 5, stockASUS);
    mostrarInventario("MacBook Air M2", 29500, 3, stockMacBook);
    cout << "\n--- Componentes ---" << endl;
    mostrarInventario("Procesador AMD Ryzen 5 5600", 3500, 5, stockProcesador);
    mostrarInventario("Memoria RAM DDR4 16GB", 1200, 8, stockMemoria);
    mostrarInventario("SSD NVMe 1TB", 2200, 6, stockSSD);
    cout << "\n--- Telefonos ---" << endl;
    mostrarInventario("Samsung Galaxy S25 Ultra", 38500, 2, stockSamsungUltra);
    mostrarInventario("iPhone 16 Pro Max", 45000, 2, stockIphoneProMax);
    mostrarInventario("Xiaomi 15 Ultra", 36000, 2, stockXiaomiUltra);
    cout << "\n--- Audio y Video ---" << endl;
    mostrarInventario("Audifonos JBL Tune 510BT", 1200, 6, stockAudifonosJBL);
    mostrarInventario("Monitor LG 24 pulgadas", 4500, 5, stockMonitorLG);
    mostrarInventario("Parlante JBL Flip 6", 3500, 3, stockParlanteJBL);
    cout << "\n--- Gaming ---" << endl;
    mostrarInventario("PlayStation 5 Slim", 14500, 3, stockPlayStation5);
    mostrarInventario("Xbox Series S", 8500, 3, stockXboxSeriesS);
    mostrarInventario("Nintendo Switch OLED", 9500, 2, stockNintendoSwitch);
    cout << "\n--- Redes y Conectividad ---" << endl;
    mostrarInventario("Router TP-Link Archer C6", 1500, 5, stockRouterArcherC6);
    mostrarInventario("Adaptador Wi-Fi USB", 450, 8, stockAdaptadorWiFi);
    mostrarInventario("Cable de red CAT6 (rollo)", 1200, 4, stockCableRedCAT6);
}

void mostrarInventario(string nombre, int precio, int inicial, int actual)
{
    cout << "\nProducto: " << nombre << endl;
    cout << "Precio: L " << precio << endl;
    cout << "Existencias iniciales: " << inicial << endl;
    cout << "Unidades vendidas: " << inicial - actual << endl;
    cout << "Existencias disponibles: " << actual << endl;
}

void consultarVentas()
{
    cout << "\n========== REPORTE DE VENTAS ==========" << endl;
    cout << "Numero de facturas generadas: " << numeroFactura - 1 << endl;
    cout << "Total de ventas acumuladas: L " << ventasAcumuladas << endl;
    cout << "Unidades vendidas: " << unidadesVendidas << endl;
}
