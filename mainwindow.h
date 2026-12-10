#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QTabWidget>
#include <QMainWindow>
#include <QLabel>
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGridLayout>
#include <QImage>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>
#include <QComboBox>
#include <QLineEdit>
#include <QCheckBox>
#include "calibracion.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void cargarImagen();
    void procesarImagen();
    void guardarConfiguracion();
    void cargarConfiguracion();
    void guardarImagenLayout();
    void mostrarInformacion();
    void restaurarValores();
    void abrirAutocalibracion();
    void buscarActualizacion();

private:
    QWidget *contenedorImagenes;
    // Elementos de la interfaz
    QLabel *lblImagenOriginal;
    QLabel *lblImagenDiagnostico;
    QLabel *lblImagenParametrica;
    QLabel *lblImagenResultado;
    QLabel *lblSinImagen;
    QLabel *lblRutaArchivo;
    QLabel *lblInfoNombre;
    QLabel *lblInfoResolucion;
    QLabel *lblInfoResolucionNueva;
    QLabel *lblColoniasA;
    QLabel *lblColoniasB;
    QLabel *lblColoniasC;
    QTabWidget *pestanas;
    QWidget *pagVerdes;
    QPushButton *btnGuardarConfig;
    QPushButton *btnGuardarImagen;
    QComboBox *comboBacterias;
    QLineEdit *txtIdPlaca;
    QPushButton *btnInfo;

    // Controles de parámetros
    QSpinBox *spinResolucion;
    QSpinBox *spinAngulo;
    QSpinBox *spinZonaMuerta;
    QSpinBox *spinRadioMin, *spinRadioMax;
    QSpinBox *spinHough1, *spinHough2;
    QSpinBox *spinReduccionRadio;
    QSpinBox *spinFondo, *spinUmbralOscuro;
    QSpinBox *spinUmbralMagenta, *spinSatAzul;
    QSpinBox *spinAreaMinAzul, *spinFraccionAzul;
    QSpinBox *spinAreaMin, *spinAreaMax;
    QSpinBox *spinTonoVerdeMin, *spinTonoVerdeMax;
    QSpinBox *spinSatVerde, *spinFraccionVerde;

    QCheckBox *chkMostrarOriginal;
    QCheckBox *chkMostrarDiagnostico;
    QCheckBox *chkMostrarRGB;
    QCheckBox *chkMostrarResultado;
    QCheckBox *chkDividirLinea;
    QCheckBox *chkMostrarPuntos;
    QCheckBox *chkRecortarPlaca;
    QCheckBox *chkVerdesPalidas;

    // Datos de OpenCV
    cv::Mat imagenOriginal;
    cv::Mat imgProcesada;
    cv::Rect rectPlaca;
    cv::Vec3i circuloPlaca;
    bool hayCirculo = false;

    int totalColoniasContadas;
    bool pausarProceso = false;

    // Métodos auxiliares
    void inicializarUI();
    QSpinBox* crearSpinBox(int min, int max, int valorInicial);
    void agregarParametro(QGridLayout *layout, const QString &nombre, QSpinBox *spin);
    QImage matToQImage(const cv::Mat &mat);
    QImage componerImagenGuardado();
    void mostrarImagen(QLabel *destino, const QImage &imagen, const QString &titulo);
    void mostrarDesactivada(QLabel *destino, const QString &nombre, const QSize &tamImagen);
    void acomodarCapas();
    void calibrar(const QVector<Marca> &marcas);
    bool modoVerde() const;
    void actualizarModoVerde();
};

#endif // MAINWINDOW_H