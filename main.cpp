#include "../common/types/types.h"
#include "MainWindow.h"

#include <QApplication>
#include <QTimeEdit>
#include <QLineEdit>
#include <QDateTimeEdit>
#include <QItemEditorFactory>
#include <QStyledItemDelegate>

class MyTimeEdit : public QTimeEdit {
public:
    explicit MyTimeEdit(QWidget *parent=nullptr) : QTimeEdit(parent) {
        setDisplayFormat(QStringLiteral("HH:mm:ss"));
        setCurrentSection(QDateTimeEdit::SecondSection);
    }
};

int main(int argc, char *argv[])
{
    qRegisterMetaType<QList<QList<QVariant>>>();
    QCoreApplication::setOrganizationName("Icinger Power");
    QCoreApplication::setOrganizationDomain("ecomelitepro.com");
    QCoreApplication::setApplicationName("Strategy Timers");
    QApplication a(argc, argv);
    auto *factory = new QItemEditorFactory;
    factory->registerEditor(QMetaType::QTime,
                            new QStandardItemEditorCreator<MyTimeEdit>);
    factory->registerEditor(QMetaType::QString,
                            new QStandardItemEditorCreator<QLineEdit>);
    QItemEditorFactory::setDefaultFactory(factory);
    MainWindow w;
    w.show();
    return a.exec();
}
