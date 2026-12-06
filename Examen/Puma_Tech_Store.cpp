stockIphoneProMax = stockIphoneProMax - cantidadIphoneProMax;
    stockIphonePro = stockIphonePro - cantidadIphonePro;
    stockXiaomiUltra = stockXiaomiUltra - cantidadXiaomiUltra;
    stockGooglePixel = stockGooglePixel - cantidadGooglePixel;
    // Audio y Video
    stockAudifonosJBL = stockAudifonosJBL - cantidadAudifonosJBL;
    stockAudifonosLogitech = stockAudifonosLogitech - cantidadAudifonosLogitech;
    stockParlanteJBL = stockParlanteJBL - cantidadParlanteJBL;
    stockMonitorLG = stockMonitorLG - cantidadMonitorLG;
    stockWebcamLogitech = stockWebcamLogitech - cantidadWebcamLogitech;
    stockMicrofonoHyperX = stockMicrofonoHyperX - cantidadMicrofonoHyperX;
    // Gaming
    stockPlayStation5 = stockPlayStation5 - cantidadPlayStation5;
    stockXboxSeriesS = stockXboxSeriesS - cantidadXboxSeriesS;
    stockNintendoSwitch = stockNintendoSwitch - cantidadNintendoSwitch;
    stockControlXbox = stockControlXbox - cantidadControlXbox;
    stockControlDualSense = stockControlDualSense - cantidadControlDualSense;
    stockTecladoRedragon = stockTecladoRedragon - cantidadTecladoRedragon;
    // Redes y Conectividad
    stockRouterArcherC6 = stockRouterArcherC6 - cantidadRouterArcherC6;
    stockRouterAX1500 = stockRouterAX1500 - cantidadRouterAX1500;
    stockAdaptadorWiFi = stockAdaptadorWiFi - cantidadAdaptadorWiFi;
    stockSwitchEthernet = stockSwitchEthernet - cantidadSwitchEthernet;
    stockCableRedCAT6 = stockCableRedCAT6 - cantidadCableRedCAT6;
    stockRepetidorWiFi = stockRepetidorWiFi - cantidadRepetidorWiFi;
}

// Recorre las categorias y muestra el estado de los 36 productos.
void consultarInventario()
{
    cout << "\n========== CONSULTA DE INVENTARIO ==========" << endl;

    cout << "\n========== DESKTOP/LAPTOPS ==========" << endl;

    mostrarInventario("PC Desktop Gaming", 28500, 5, stockPCGaming);
    mostrarInventario("PC Desktop Oficina", 14500, 4, stockPCOficina);
    mostrarInventario("Laptop HP Pavilion", 18900, 5, stockHP);
    mostrarInventario("Lenovo ThinkPad", 23500, 6, stockLenovo);
    mostrarInventario("ASUS TUF Gaming", 32900, 5, stockASUS);
    mostrarInventario("MacBook Air M2", 29500, 3, stockMacBook);
    cout << "\n========== COMPONENTES ==========" << endl;

    mostrarInventario("Procesador AMD Ryzen 5 5600", 3500, 5, stockProcesador);
    mostrarInventario("Memoria RAM DDR4 16GB", 1200, 8, stockMemoria);
    mostrarInventario("SSD NVMe 1TB", 2200, 6, stockSSD);
    mostrarInventario("Tarjeta grafica RTX 4060", 9500, 3, stockTarjetaGrafica);
    mostrarInventario("Fuente de poder 650W", 1800, 5, stockFuentePoder);
    mostrarInventario("Motherboard B550", 3200, 4, stockMotherboard);

    cout << "\n========== TELEFONOS ==========" << endl;

    mostrarInventario("Samsung Galaxy S25 Ultra", 38500, 2, stockSamsungUltra);
    mostrarInventario("Samsung Galaxy S25+", 29500, 3, stockSamsungPlus);
    mostrarInventario("iPhone 16 Pro Max", 45000, 2, stockIphoneProMax);
    mostrarInventario("iPhone 16 Pro", 39500, 3, stockIphonePro);
    mostrarInventario("Xiaomi 15 Ultra", 36000, 2, stockXiaomiUltra);
    mostrarInventario("Google Pixel 9 Pro XL", 32000, 2, stockGooglePixel);

    cout << "\n========== AUDIO Y VIDEO ==========" << endl;

    mostrarInventario("Audifonos JBL Tune 510BT", 1200, 6, stockAudifonosJBL);
    mostrarInventario("Audifonos Logitech G435", 2000, 4, stockAudifonosLogitech);
    mostrarInventario("Parlante JBL Flip 6", 3500, 3, stockParlanteJBL);
    mostrarInventario("Monitor LG 24 pulgadas", 4500, 5, stockMonitorLG);
    mostrarInventario("Webcam Logitech C920", 2200, 4, stockWebcamLogitech);
    mostrarInventario("Microfono HyperX SoloCast", 2500, 3, stockMicrofonoHyperX);

    cout << "\n========== GAMING ==========" << endl;

    mostrarInventario("PlayStation 5 Slim", 14500, 3, stockPlayStation5);
    mostrarInventario("Xbox Series S", 8500, 3, stockXboxSeriesS);
    mostrarInventario("Nintendo Switch OLED", 9500, 2, stockNintendoSwitch);
    mostrarInventario("Control Xbox Wireless", 1800, 6, stockControlXbox);
    mostrarInventario("Control DualSense PS5", 2000, 5, stockControlDualSense);
    mostrarInventario("Teclado mecanico Redragon", 1500, 5, stockTecladoRedragon);

    cout << "\n========== REDES Y CONECTIVIDAD ==========" << endl;

    mostrarInventario("Router TP-Link Archer C6", 1500, 5, stockRouterArcherC6);
    mostrarInventario("Router TP-Link AX1500", 2500, 4, stockRouterAX1500);
    mostrarInventario("Adaptador Wi-Fi USB", 450, 8, stockAdaptadorWiFi);
    mostrarInventario("Switch Ethernet 8 puertos", 900, 5, stockSwitchEthernet);
    mostrarInventario("Cable de red CAT6 (rollo)", 1200, 4, stockCableRedCAT6);
    mostrarInventario("Repetidor Wi-Fi TP-Link", 1000, 5, stockRepetidorWiFi);
}

// Calcula las unidades vendidas y muestra los datos de un producto.
void mostrarInventario(string nombre, int precio, int inicial, int actual)
{
    // La diferencia entre stock inicial y actual equivale a las unidades vendidas.
    int vendidas = inicial - actual;

    cout << "\nProducto: " << nombre << endl;
    cout << "Precio: L " << precio << endl;
    cout << "Existencias iniciales: " << inicial << endl;
    cout << "Unidades vendidas: " << vendidas << endl;
    cout << "Existencias disponibles: " << actual << endl;
}

// Muestra las facturas emitidas, el monto acumulado y las unidades vendidas.
void consultarVentas()
{
    cout << "\n========== REPORTE DE VENTAS ==========" << endl;

    cout << "\nNumero de facturas generadas: " << numeroFactura - 1 << endl;
    cout << "Total de ventas acumuladas: L " << ventasAcumuladas << endl;
    cout << "Unidades vendidas: " << unidadesVendidas << endl;
}