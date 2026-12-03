#include "base_de_datos.h"
#include "logica.h"

#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QFrame>
#include <QTableWidget>
#include <QHeaderView>
#include <QProgressBar>

const QString ESTILO_GLOBAL = R"(
    QWidget {
        background-color: #121212;
        color: #e0e0e0;
        font-family: "Segoe UI", Arial, sans-serif;
    }
    QComboBox, QSpinBox {
        background-color: #2b2b2b;
        border: 1px solid #4a4a4a;
        padding: 5px;
        color: #e0e0e0;
    }
    QTableWidget {
        background-color: #1a1a1a;
        border: 1px solid #333;
        gridline-color: #333;
    }
    QHeaderView::section {
        background-color: #2b2b2b;
        color: #c9a45c;
        padding: 4px;
        border: 1px solid #333;
    }
    QPushButton#btnPrincipal {
        background-color: #c9a45c;
        color: #1a1a1a;
        font-weight: bold;
        font-size: 16px;
        padding: 10px 20px;
        border: 2px solid #8b6b3d;
        border-radius: 5px;
    }
    QPushButton#btnPrincipal:hover {
        background-color: #dfb96c;
    }
    QPushButton#btnAdd {
        background-color: #3498db;
        color: white;
        font-weight: bold;
        border-radius: 3px;
        padding: 5px;
    }
    QPushButton#btnVolver {
        background-color: #444;
        color: white;
        font-weight: bold;
        border-radius: 5px;
        padding: 10px 20px;
    }
    QLabel#titulo {
        font-size: 24px;
        font-weight: bold;
        color: #c9a45c;
    }
    QLabel#total {
        font-size: 16px;
        font-weight: bold;
        color: #c9a45c;
    }
    QProgressBar {
        border: 1px solid #333;
        border-radius: 5px;
        background-color: #222;
        height: 20px;
        text-align: center;
    }
    QProgressBar::chunk {
        background-color: #3498db;
    }
)";

struct PanelEjercito {
    QComboBox* comboFaccion;
    QComboBox* comboTropa;
    QSpinBox* spinCantidad;
    QTableWidget* tabla;
    QLabel* labelTotal;
    map_t ejercito;
};

struct Stats {
    int total = 0;
    int poder = 0;
    int infanteria = 0;
    int arqueros = 0;
    int caballeria = 0;
};

std::pair<int, int> obtenerRangoFaccion(int index) {
    switch (index) {
    case 0: return {0, 8};   case 1: return {9, 18};  case 2: return {19, 28};
    case 3: return {29, 37}; case 4: return {38, 43}; case 5: return {44, 53};
    case 6: return {54, 67}; default: return {0, 0};
    }
}

Stats calcularStats(const map_t& ejercito) {
    Stats s;
    for (auto const& [id, cant] : ejercito) {
        s.total += cant;
        s.poder += base_de_datos[id].poder * cant;
        if (base_de_datos[id].rol == "Infantería") s.infanteria += cant;
        else if (base_de_datos[id].rol == "Arquero" || base_de_datos[id].rol == "Arquero a caballo") s.arqueros += cant;
        else if (base_de_datos[id].rol == "Caballería") s.caballeria += cant;
    }
    return s;
}

void actualizarInterfaz(PanelEjercito* panel) {
    panel->tabla->setRowCount(0);
    int row = 0;
    for (auto const& [id, cant] : panel->ejercito) {
        panel->tabla->insertRow(row);
        panel->tabla->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(base_de_datos[id].nombre)));
        panel->tabla->setItem(row, 1, new QTableWidgetItem(QString::number(cant)));

        QPushButton* btnQuitar = new QPushButton("X");
        btnQuitar->setStyleSheet("background-color: #e74c3c; color: white; font-weight: bold; border-radius: 3px;");
        QObject::connect(btnQuitar, &QPushButton::clicked, [panel, id]() {
            panel->ejercito.erase(id);
            actualizarInterfaz(panel);
        });
        panel->tabla->setCellWidget(row, 2, btnQuitar);
        row++;
    }
    ejercito E = eic_tropas(panel->ejercito);
    panel->labelTotal->setText(QString("Total: %1 soldados | Poder: %2").arg(E.cantidad).arg(E.poder));
}

void actualizarComboTropas(PanelEjercito* panel) {
    panel->comboTropa->clear();
    auto rango = obtenerRangoFaccion(panel->comboFaccion->currentIndex());
    for (int i = rango.first; i <= rango.second; ++i) {
        panel->comboTropa->addItem(QString::fromStdString(base_de_datos[i].nombre), i);
    }
}

QWidget* crearPanelEjercito(PanelEjercito* panel, const QString& titulo, const QColor& colorBorde) {
    QFrame* frame = new QFrame();
    frame->setStyleSheet(QString("QFrame { border: 2px solid %1; border-radius: 10px; background-color: #1e1e1e; }").arg(colorBorde.name()));
    QVBoxLayout* layoutPrincipal = new QVBoxLayout(frame);

    QLabel* lblTitulo = new QLabel(titulo);
    lblTitulo->setObjectName("titulo");
    lblTitulo->setAlignment(Qt::AlignCenter);
    layoutPrincipal->addWidget(lblTitulo);

    QHBoxLayout* layoutAdd = new QHBoxLayout();
    panel->comboFaccion = new QComboBox();
    panel->comboFaccion->addItems({"Reino Nórdico", "Reino de Vaegir", "Reino de Swadia", "Reino de Rhodok", "Kanato Khergita", "Sultanato Sarraní", "Mercenarios"});
    panel->comboTropa = new QComboBox();
    panel->spinCantidad = new QSpinBox();
    panel->spinCantidad->setRange(1, 999);
    QPushButton* btnAdd = new QPushButton("+");
    btnAdd->setObjectName("btnAdd");
    btnAdd->setFixedWidth(30);

    layoutAdd->addWidget(panel->comboFaccion, 1);
    layoutAdd->addWidget(panel->comboTropa, 2);
    layoutAdd->addWidget(panel->spinCantidad);
    layoutAdd->addWidget(btnAdd);
    layoutPrincipal->addLayout(layoutAdd);

    panel->tabla = new QTableWidget(0, 3);
    panel->tabla->setHorizontalHeaderLabels({"Tropa", "Cant.", ""});
    panel->tabla->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    panel->tabla->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    panel->tabla->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    panel->tabla->verticalHeader()->setVisible(false);
    panel->tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    panel->tabla->setSelectionMode(QAbstractItemView::NoSelection);
    layoutPrincipal->addWidget(panel->tabla);

    panel->labelTotal = new QLabel("Total: 0 soldados");
    panel->labelTotal->setObjectName("total");
    panel->labelTotal->setAlignment(Qt::AlignCenter);
    layoutPrincipal->addWidget(panel->labelTotal);

    QObject::connect(panel->comboFaccion, &QComboBox::currentIndexChanged, [panel]() { actualizarComboTropas(panel); });
    QObject::connect(btnAdd, &QPushButton::clicked, [panel]() {
        int id = panel->comboTropa->currentData().toInt();
        panel->ejercito[id] += panel->spinCantidad->value();
        panel->spinCantidad->setValue(1);
        actualizarInterfaz(panel);
    });

    actualizarComboTropas(panel);
    return frame;
}

// Función auxiliar para crear una barra de comparación (Foto 2)
QWidget* crearBarraComparacion(const QString& nombre, int val1, int val2) {
    QWidget* w = new QWidget();
    QVBoxLayout* l = new QVBoxLayout(w);
    l->setContentsMargins(0, 5, 0, 5);

    QLabel* lbl = new QLabel(nombre);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setStyleSheet("font-weight: bold; color: #c9a45c;");
    l->addWidget(lbl);

    QHBoxLayout* hL = new QHBoxLayout();
    QLabel* v1 = new QLabel(QString::number(val1));
    v1->setFixedWidth(40);
    v1->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    QProgressBar* pb1 = new QProgressBar();
    pb1->setMaximum(100);
    pb1->setValue(val1 + val2 == 0 ? 50 : (val1 * 100) / (val1 + val2));
    pb1->setTextVisible(false);
    pb1->setStyleSheet("QProgressBar::chunk { background-color: #3498db; }");

    QProgressBar* pb2 = new QProgressBar();
    pb2->setMaximum(100);
    pb2->setValue(val1 + val2 == 0 ? 50 : (val2 * 100) / (val1 + val2));
    pb2->setInvertedAppearance(true); // Hace que se llene de derecha a izquierda
    pb2->setTextVisible(false);
    pb2->setStyleSheet("QProgressBar::chunk { background-color: #e74c3c; }");

    QLabel* v2 = new QLabel(QString::number(val2));
    v2->setFixedWidth(40);
    v2->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    hL->addWidget(v1);
    hL->addWidget(pb1);
    hL->addWidget(pb2);
    hL->addWidget(v2);
    l->addLayout(hL);

    return w;
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyleSheet(ESTILO_GLOBAL);

    QWidget ventana;
    ventana.setWindowTitle("⚔ Comparador - Mount & Blade");
    ventana.resize(1200, 800);

    QStackedWidget* stack = new QStackedWidget(&ventana);

    // --- PÁGINA 1: SELECCIÓN ---
    QWidget* paginaSeleccion = new QWidget();
    QVBoxLayout* layoutPagina1 = new QVBoxLayout(paginaSeleccion);
    QLabel* lblHeader = new QLabel("Preparación de la Batalla");
    lblHeader->setObjectName("titulo");
    lblHeader->setAlignment(Qt::AlignCenter);
    layoutPagina1->addWidget(lblHeader);

    QHBoxLayout* layoutEjercitos = new QHBoxLayout();
    PanelEjercito* panelJugador = new PanelEjercito();
    PanelEjercito* panelEnemigo = new PanelEjercito();
    layoutEjercitos->addWidget(crearPanelEjercito(panelJugador, "Tu Ejército", QColor("#3498db")));
    layoutEjercitos->addWidget(crearPanelEjercito(panelEnemigo, "Ejército Enemigo", QColor("#e74c3c")));
    layoutPagina1->addLayout(layoutEjercitos, 1);

    QPushButton* btnComparar = new QPushButton("⚔ Comparar Ejércitos");
    btnComparar->setObjectName("btnPrincipal");
    layoutPagina1->addWidget(btnComparar, 0, Qt::AlignCenter);

    // --- PÁGINA 2: RESULTADOS ---
    QWidget* paginaResultados = new QWidget();
    QVBoxLayout* layoutPagina2 = new QVBoxLayout(paginaResultados);

    QLabel* lblHeader2 = new QLabel("Resultado del Análisis");
    lblHeader2->setObjectName("titulo");
    lblHeader2->setAlignment(Qt::AlignCenter);
    layoutPagina2->addWidget(lblHeader2);

    // Contenedor dinámico para las barras
    QVBoxLayout* layoutBarras = new QVBoxLayout();
    layoutPagina2->addLayout(layoutBarras);

    // Texto de conclusión
    QLabel* lblConclusion = new QLabel();
    lblConclusion->setWordWrap(true);
    lblConclusion->setAlignment(Qt::AlignCenter);
    lblConclusion->setStyleSheet("font-size: 18px; padding: 20px; background-color: #1a1a1a; border: 1px solid #c9a45c; border-radius: 10px;");
    layoutPagina2->addWidget(lblConclusion);

    QPushButton* btnVolver = new QPushButton("Volver a la Selección");
    btnVolver->setObjectName("btnVolver");
    layoutPagina2->addWidget(btnVolver, 0, Qt::AlignCenter);

    stack->addWidget(paginaSeleccion);
    stack->addWidget(paginaResultados);

    // --- LÓGICA DE TRANSICIÓN Y CÁLCULO ---
    QObject::connect(btnComparar, &QPushButton::clicked, [=]() {
        if (panelJugador->ejercito.empty() || panelEnemigo->ejercito.empty()) return;

        // 1. Calcular estadísticas
        Stats s1 = calcularStats(panelJugador->ejercito);
        Stats s2 = calcularStats(panelEnemigo->ejercito);

        // 2. Limpiar barras anteriores
        QLayoutItem* item;
        while ((item = layoutBarras->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }

        // 3. Añadir nuevas barras
        layoutBarras->addWidget(crearBarraComparacion("Cantidad Total de Tropas", s1.total, s2.total));
        layoutBarras->addWidget(crearBarraComparacion("Poder de Combate Total", s1.poder, s2.poder));
        layoutBarras->addWidget(crearBarraComparacion("Infantería", s1.infanteria, s2.infanteria));
        layoutBarras->addWidget(crearBarraComparacion("Arquería", s1.arqueros, s2.arqueros));
        layoutBarras->addWidget(crearBarraComparacion("Caballería", s1.caballeria, s2.caballeria));

        // 4. Generar conclusión
        if (s1.poder > s2.poder) {
            lblConclusion->setText(QString("<span style='color:#3498db; font-size: 24px;'>🏆 ¡Victoria para Tu Ejército!</span><br><br>"
                                           "Tu ejército tiene una ventaja de poder de <b>%1 puntos</b> sobre el enemigo.").arg(s1.poder - s2.poder));
        } else if (s2.poder > s1.poder) {
            lblConclusion->setText(QString("<span style='color:#e74c3c; font-size: 24px;'>💀 Derrota Inminente</span><br><br>"
                                           "El ejército enemigo es superior por <b>%1 puntos de poder</b>.").arg(s2.poder - s1.poder));
        } else {
            lblConclusion->setText("<span style='color:#c9a45c; font-size: 24px;'>⚖ Empate Técnico</span><br><br>"
                                   "Ambos ejércitos tienen exactamente el mismo poder. La batalla será una carnicería.");
        }

        stack->setCurrentIndex(1);
    });

    QObject::connect(btnVolver, &QPushButton::clicked, [=]() {
        stack->setCurrentIndex(0);
    });

    QVBoxLayout* layoutVentana = new QVBoxLayout(&ventana);
    layoutVentana->addWidget(stack);
    ventana.setLayout(layoutVentana);

    ventana.show();
    return app.exec();
}
