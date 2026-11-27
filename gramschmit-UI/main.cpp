#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTextEdit>
#include <QLabel>
#include <QMessageBox>
#include <QHeaderView>
#include "gramschmidt.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Gram-Schmidt");
    window.resize(600, 500);

    // --- Zone de saisie de n et d ---
    auto* spinN = new QSpinBox;
    spinN->setRange(1, 10);
    spinN->setValue(3);

    auto* spinD = new QSpinBox;
    spinD->setRange(1, 10);
    spinD->setValue(3);

    auto* formLayout = new QFormLayout;
    formLayout->addRow("Nombre de vecteurs (n) :", spinN);
    formLayout->addRow("Dimension (d) :", spinD);

    // --- Tableau des composantes : une ligne par vecteur uⱼ ---
    auto* table = new QTableWidget;
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Remplit les cellules vides et ajuste les en-têtes
    auto refreshTable = [table]() {
        for (int r = 0; r < table->rowCount(); ++r) {
            table->setVerticalHeaderItem(r, new QTableWidgetItem(QString("u%1").arg(r + 1)));
            for (int c = 0; c < table->columnCount(); ++c) {
                if (!table->item(r, c))
                    table->setItem(r, c, new QTableWidgetItem("0"));
            }
        }
    };

    auto updateTable = [=]() {
        table->setRowCount(spinN->value());
        table->setColumnCount(spinD->value());
        refreshTable();
    };

    updateTable();
    QObject::connect(spinN, QOverload<int>::of(&QSpinBox::valueChanged), updateTable);
    QObject::connect(spinD, QOverload<int>::of(&QSpinBox::valueChanged), updateTable);

    // --- Bouton et zone de résultats ---
    auto* button = new QPushButton("Calculer");
    auto* output = new QTextEdit;
    output->setReadOnly(true);

    QObject::connect(button, &QPushButton::clicked, [=]() {
        int n = spinN->value();
        int d = spinD->value();

        if (n > d) {
            QMessageBox::warning(&window, "Erreur",
                "Il faut n ≤ d : on ne peut pas avoir plus de vecteurs indépendants que la dimension.");
            return;
        }

        // Lecture de la matrice depuis le tableau
        Matrix u(n, Vector(d));
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < d; ++c) {
                QTableWidgetItem* item = table->item(r, c);
                u[r][c] = item ? item->text().toDouble() : 0.0;
            }
        }

        try {
            Matrix w = gramSchmidt(u);

            QString text = "Base orthonormée :\n\n";
            for (int j = 0; j < n; ++j) {
                text += QString("w%1 = (").arg(j + 1);
                for (int i = 0; i < d; ++i) {
                    text += QString::number(w[j][i], 'f', 4);
                    if (i + 1 < d) text += ", ";
                }
                text += ")\n";
            }
            output->setPlainText(text);
        } catch (const std::exception& e) {
            QMessageBox::critical(&window, "Erreur", QString::fromStdString(e.what()));
        }
    });

    // --- Mise en page ---
    auto* layout = new QVBoxLayout(&window);
    layout->addLayout(formLayout);
    layout->addWidget(new QLabel("Composantes des vecteurs :"));
    layout->addWidget(table);
    layout->addWidget(button);
    layout->addWidget(new QLabel("Résultat :"));
    layout->addWidget(output);

    window.show();
    return app.exec();
}