typedef enum {
    LIBRE = 0,
    VENDIDO = 1,
    RESERVADO = 2
} EstadoAsiento;

typedef enum {
    SIN_DESTINO = 0,
    AMBATO = 1,
    RIOBAMBA = 2,
    CUENCA = 3
} Destino;

typedef enum {
    SIN_DESCUENTO = 0,
    ESTUDIANTE = 1,
    TERCERA_EDAD = 2
} TipoDescuento;

typedef struct {
    int numero;
    EstadoAsiento estado;
    char nombre[50];
    char cedula[20];
    Destino destino;
    TipoDescuento descuento;
    double precioBase;
    double montoDescuento;
    double totalPagado;
    int ninoBrasos;
} Asiento;
/* Inicializacion y entrada de datos */
void limpiarEntrada(void);
void inicializarBus(Asiento *bus);
int leerEntero(const char *mensaje, int minimo, int maximo);
Destino seleccionarDestino(void);
TipoDescuento seleccionarDescuento(void);

double precioDestino(Destino destino);
const char *nombreDestino(Destino destino);
const char *nombreEstado(EstadoAsiento estado);
const char *nombreDescuento(TipoDescuento descuento);

/* Operaciones de venta y consulta */
void mostrarAsientos(Asiento *bus);
void venderPasaje(Asiento *bus, double *totalCobrado,
                  double *totalDescuentos, double *totalCaja,
                  int *boletosVendidos, int *destinoCantidad);
void buscarAsiento(Asiento *bus);
void cancelarViaje(Asiento *bus, double *totalCobrado,
                   double *totalDescuentos, double *totalCaja,
                   int *boletosVendidos, int *destinoCantidad);

/* Resumen final */
void mostrarResumen(double totalCobrado, double totalDescuentos,
                    double totalCaja, int boletosVendidos,
                    const int *destinoCantidad);
