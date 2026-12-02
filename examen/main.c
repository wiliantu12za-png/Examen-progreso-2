#include "boletos.h"
#include <stdio.h>

int main(void) {
    Asiento bus[40];
    double totalCobrado = 0.0;
    double totalDescuentos = 0.0;
    double totalCaja = 0.0;
    int boletosVendidos = 0;
    int destinoCantidad[3] = {0, 0, 0};

    inicializarBus(bus);

    for (;;) {
        printf("\n========================================\n");
        printf(" COOPERATIVA QUITO - CUENCA\n");
        printf("========================================\n");
        printf("1. Vender pasaje\n");
        printf("2. Mostrar asientos libres y vendidos\n");
        printf("3. Buscar datos de un asiento\n");
        printf("4. Cancelar viaje vendido\n");
        printf("5. Mostrar resumen y totales\n");
        printf("6. Salir\n");

        int opcion = leerEntero("Seleccione una opcion: ", 1, 6);

        switch (opcion) {
            case 1:
                venderPasaje(bus, &totalCobrado, &totalDescuentos,
                             &totalCaja, &boletosVendidos,
                             destinoCantidad);
                break;

            case 2:
                mostrarAsientos(bus);
                break;

            case 3:
                buscarAsiento(bus);
                break;

            case 4:
                cancelarViaje(bus, &totalCobrado, &totalDescuentos,
                              &totalCaja, &boletosVendidos,
                              destinoCantidad);
                break;

            case 5:
                mostrarResumen(totalCobrado, totalDescuentos,
                               totalCaja, boletosVendidos,
                               destinoCantidad);
                break;

            case 6:
                printf("Programa finalizado.\n");
                return 0;

            default:
                printf("Opcion invalida.\n");
                break;
        }
    }
}
