#include "boletos.h"
#include <stdio.h>
#include <string.h>

void limpiarEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void inicializarBus(Asiento *bus) {
    for (int i = 0; i < 40; i++) {
        Asiento *asiento = bus + i;
        asiento->numero = i + 1;
        asiento->estado = LIBRE;
        asiento->nombre[0] = '\0';
        asiento->cedula[0] = '\0';
        asiento->destino = SIN_DESTINO;
        asiento->descuento = SIN_DESCUENTO;
        asiento->precioBase = 0.0;
        asiento->montoDescuento = 0.0;
        asiento->totalPagado = 0.0;
        asiento->ninoBrasos = 0;
    }

    (bus + 0)->estado = RESERVADO;
    (bus + 1)->estado = RESERVADO;
}

double precioDestino(Destino destino) {
    if (destino == AMBATO) return 4.5;
    if (destino == RIOBAMBA) return 6.0;
    if (destino == CUENCA) return 12.0;
    return 0.0;
}

const char *nombreDestino(Destino destino) {
    if (destino == AMBATO) return "Ambato";
    if (destino == RIOBAMBA) return "Riobamba";
    if (destino == CUENCA) return "Cuenca";
    return "Sin destino";
}

const char *nombreEstado(EstadoAsiento estado) {
    if (estado == LIBRE) return "LIBRE";
    if (estado == VENDIDO) return "VENDIDO";
    return "RESERVADO";
}

const char *nombreDescuento(TipoDescuento descuento) {
    if (descuento == ESTUDIANTE) return "Estudiante (30%)";
    if (descuento == TERCERA_EDAD) return "Tercera edad (50%)";
    return "Ninguno";
}

int leerEntero(const char *mensaje, int minimo, int maximo) {
    int valor;
    for (;;) {
        printf("%s", mensaje);
        if (scanf("%d", &valor) == 1) {
            limpiarEntrada();
            if (valor >= minimo && valor <= maximo) return valor;
        } else {
            limpiarEntrada();
        }
        printf("Ingrese un valor entre %d y %d.\n", minimo, maximo);
    }
}

Destino seleccionarDestino(void) {
    printf("\nDESTINOS Y TARIFAS:\n");
    printf("1. Quito - Ambato  : $4.50\n");
    printf("2. Quito - Riobamba: $6.00\n");
    printf("3. Quito - Cuenca  : $12.00\n");
    return (Destino)leerEntero("Seleccione destino: ", 1, 3);
}

TipoDescuento seleccionarDescuento(void) {
    printf("\nTipo de pasajero:\n");
    printf("1. Sin descuento\n");
    printf("2. Estudiante (30%%)\n");
    printf("3. Tercera edad (50%%)\n");

    int opcion = leerEntero("Seleccione opcion: ", 1, 3);
    if (opcion == 2) return ESTUDIANTE;
    if (opcion == 3) return TERCERA_EDAD;
    return SIN_DESCUENTO;
}

void mostrarAsientos(Asiento *bus) {
    printf("\nESTADO DE ASIENTOS\n");
    for (int i = 0; i < 40; i++) {
        Asiento *asiento = bus + i;
        printf("Asiento %2d: %-9s", asiento->numero,
               nombreEstado(asiento->estado));

        if ((i + 1) % 4 == 0) printf("\n");
        else printf(" | ");
    }
    printf("\nLos asientos 1 y 2 son reservados permanentemente.\n");
}

void venderPasaje(Asiento *bus, double *totalCobrado,
                  double *totalDescuentos, double *totalCaja,
                  int *boletosVendidos, int *destinoCantidad) {
    int numero;
    int modo = leerEntero(
        "Seleccione asiento: 1=Por orden 2=Elegir asiento: ", 1, 2);

    if (modo == 1) {
        numero = 0;
        for (int i = 2; i < 40; i++) {
            if ((bus + i)->estado == LIBRE) {
                numero = i + 1;
                break;
            }
        }

        if (numero == 0) {
            printf("No quedan asientos libres.\n");
            return;
        }

        printf("Asiento asignado por orden: %d\n", numero);
    } else {
        numero = leerEntero("Ingrese numero de asiento (3-40): ", 3, 40);
    }

    Asiento *asiento = bus + (numero - 1);

    if (asiento->estado == VENDIDO) {
        printf("El asiento %d ya esta vendido.\n", numero);
        return;
    }
    if (asiento->estado == RESERVADO) {
        printf("El asiento %d esta reservado y no puede venderse.\n", numero);
        return;
    }

    printf("Nombre del pasajero: ");
    fgets(asiento->nombre, sizeof(asiento->nombre), stdin);
    if (strchr(asiento->nombre, '\n') == NULL) limpiarEntrada();
    asiento->nombre[strcspn(asiento->nombre, "\r\n")] = '\0';

    printf("Cedula: ");
    fgets(asiento->cedula, sizeof(asiento->cedula), stdin);
    if (strchr(asiento->cedula, '\n') == NULL) limpiarEntrada();
    asiento->cedula[strcspn(asiento->cedula, "\r\n")] = '\0';

    asiento->destino = seleccionarDestino();
    asiento->descuento = seleccionarDescuento();

    int opcionNino = leerEntero("¿Viaja con un niño? 1=Si 2=No: ", 1, 2);
    int ninoEnBrazos = 0;

    if (opcionNino == 1) {
        int opcionBrazos = leerEntero(
            "¿El niño puede ir en brazos? 1=Si 2=No: ", 1, 2);
        ninoEnBrazos = (opcionBrazos == 1) ? 1 : 0;
    }

    asiento->ninoBrasos = ninoEnBrazos;
    asiento->precioBase = precioDestino(asiento->destino);

    /* Si el niño no puede ir en brazos, paga un pasaje normal. */
    if (opcionNino == 1 && ninoEnBrazos == 0) {
        asiento->precioBase += precioDestino(asiento->destino);
    }

    if (asiento->descuento == ESTUDIANTE)
        asiento->montoDescuento = asiento->precioBase * 0.30;
    else if (asiento->descuento == TERCERA_EDAD)
        asiento->montoDescuento = asiento->precioBase * 0.50;
    else
        asiento->montoDescuento = 0.0;

    asiento->totalPagado = asiento->precioBase - asiento->montoDescuento;
    asiento->estado = VENDIDO;

    *totalCobrado += asiento->totalPagado;
    *totalDescuentos += asiento->montoDescuento;
    *totalCaja += asiento->totalPagado;
    (*boletosVendidos)++;
    *(destinoCantidad + asiento->destino - 1) += 1;

    printf("\n--- BOLETO VENDIDO ---\n");
    printf("Asiento: %d\n", asiento->numero);
    printf("Pasajero: %s\n", asiento->nombre);
    printf("Cedula: %s\n", asiento->cedula);
    printf("Destino: Quito - %s\n", nombreDestino(asiento->destino));
    printf("Niño en brazos: %s\n",
           opcionNino == 1 && ninoEnBrazos == 1 ? "Si" : "No");
    printf("Precio: $%.2f\n", asiento->precioBase);
    printf("Descuento: $%.2f (%s)\n",
           asiento->montoDescuento, nombreDescuento(asiento->descuento));
    printf("TOTAL A PAGAR: $%.2f\n", asiento->totalPagado);
}

void buscarAsiento(Asiento *bus) {
    int numero = leerEntero("Ingrese numero de asiento (1-40): ", 1, 40);
    Asiento *asiento = bus + (numero - 1);

    printf("\nDATOS DEL ASIENTO %d\n", numero);
    printf("Estado: %s\n", nombreEstado(asiento->estado));

    if (asiento->estado == VENDIDO) {
        printf("Pasajero: %s\n", asiento->nombre);
        printf("Cedula: %s\n", asiento->cedula);
        printf("Destino: Quito - %s\n", nombreDestino(asiento->destino));
        printf("Tipo: %s\n", nombreDescuento(asiento->descuento));
        printf("Niño en brazos: %s\n", asiento->ninoBrasos ? "Si" : "No");
        printf("Precio original: $%.2f\n", asiento->precioBase);
        printf("Descuento: $%.2f\n", asiento->montoDescuento);
        printf("Total pagado: $%.2f\n", asiento->totalPagado);
    } else if (asiento->estado == RESERVADO) {
        printf("Este asiento esta reservado permanentemente.\n");
    } else {
        printf("El asiento esta disponible para venta.\n");
    }
}

void cancelarViaje(Asiento *bus, double *totalCobrado,
                   double *totalDescuentos, double *totalCaja,
                   int *boletosVendidos, int *destinoCantidad) {
    int numero = leerEntero("Ingrese asiento vendido a cancelar (3-40): ", 3, 40);
    Asiento *asiento = bus + (numero - 1);

    if (asiento->estado != VENDIDO) {
        printf("El asiento %d no tiene un viaje vendido.\n", numero);
        return;
    }

    /* Se devuelve al pasajero el 90% y se retiene el 10%. */
    double devuelve = asiento->totalPagado * 0.90;

    *totalCobrado -= asiento->totalPagado;
    *totalDescuentos -= asiento->montoDescuento;
    *totalCaja -= devuelve;
    (*boletosVendidos)--;
    *(destinoCantidad + asiento->destino - 1) -= 1;

    printf("\n--- VIAJE CANCELADO ---\n");
    printf("Asiento: %d\n", asiento->numero);
    printf("Pasajero: %s\n", asiento->nombre);
    printf("Valor pagado: $%.2f\n", asiento->totalPagado);
    printf("Se devuelve al pasajero: $%.2f (90%%)\n", devuelve);
    printf("La cooperativa retiene: $%.2f (10%%)\n",
           asiento->totalPagado * 0.10);

    asiento->estado = LIBRE;
    asiento->nombre[0] = '\0';
    asiento->cedula[0] = '\0';
    asiento->destino = SIN_DESTINO;
    asiento->descuento = SIN_DESCUENTO;
    asiento->precioBase = 0.0;
    asiento->montoDescuento = 0.0;
    asiento->totalPagado = 0.0;
    asiento->ninoBrasos = 0;
}

void mostrarResumen(double totalCobrado, double totalDescuentos,
                    double totalCaja, int boletosVendidos,
                    const int *destinoCantidad) {
    printf("\n--- RESUMEN FINAL ---\n");
    printf("Total cobrado (ventas vigentes): $%.2f\n", totalCobrado);
    printf("Total descuentos (ventas vigentes): $%.2f\n", totalDescuentos);
    printf("Total en caja: $%.2f\n", totalCaja);
    printf("Boletos vendidos actualmente: %d\n", boletosVendidos);
    printf("Boletos a Ambato: %d\n", *(destinoCantidad + AMBATO - 1));
    printf("Boletos a Riobamba: %d\n", *(destinoCantidad + RIOBAMBA - 1));
    printf("Boletos a Cuenca: %d\n", *(destinoCantidad + CUENCA - 1));
}
