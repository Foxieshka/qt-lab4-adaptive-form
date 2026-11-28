#include "formwindow.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDebug>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QLabel>
#include <QPushButton>
#include <QResizeEvent>
#include <QSizePolicy>
#include <QVBoxLayout>

FormWindow::FormWindow(QWidget *parent)
    : QWidget(parent)
    , m_name("Имя")
    , m_email("Email")
    , m_age("Возраст")
    , m_country(nullptr)
    , m_description("Описание")
    , m_agree(nullptr)
    , m_rootLayout(nullptr)
    , m_formLayout(nullptr)
    , m_descriptionExpanding(true)
    , m_ageExpanding(false)
{
    setupUi();
    setComfortableMode();   // стартовые отступы/зазоры

    qDebug() << "[INIT] окно создано; растяните его и смотрите [RESIZE] в логе";
}

FormWindow::~FormWindow()
{
    qDebug() << "[DESTROY] FormWindow";
}

void FormWindow::setupUi()
{
    setWindowTitle(QStringLiteral("Адаптивная форма - QSizePolicy / addStretch / margins"));
    resize(560, 620);

    // Основной вертикальный Layout окна. Его margins/spacing мы будем менять
    // кнопками «Компактный/Развёрнутый».
    m_rootLayout = new QVBoxLayout(this);

    auto *title = new QLabel(QStringLiteral("<b>Анкета</b>"), this);
    m_rootLayout->addWidget(title);

    // Форма «метка: поле». Свои margins обнуляем, чтобы общие отступы задавал
    // только m_rootLayout (иначе получили бы двойные отступы - см. разбор ошибок).
    m_formLayout = new QFormLayout();
    m_formLayout->setContentsMargins(0, 0, 0, 0);
    m_formLayout->setSpacing(8);
    m_rootLayout->addLayout(m_formLayout);

    // Имя - тянется вширь (Expanding), ввысь фиксировано.
    m_name.setHorizontalPolicy(QSizePolicy::Expanding);
    m_name.setVerticalPolicy(QSizePolicy::Fixed);
    m_name.setPlaceholderText("Иван Иванов");
    m_formLayout->addRow(QStringLiteral("&Имя:"), &m_name);

    // Email - то же поведение.
    m_email.setHorizontalPolicy(QSizePolicy::Expanding);
    m_email.setVerticalPolicy(QSizePolicy::Fixed);
    m_email.setPlaceholderText("ivan@example.com");
    m_formLayout->addRow(QStringLiteral("&Email:"), &m_email);

    // Возраст - по умолчанию зафиксирован по ширине (Fixed) и НЕ тянется.
    // Чтобы в колонке полей он не растянулся на всю ширину, оборачиваем его
    // в QHBoxLayout с addStretch(): поле занимает sizeHint, пружина - остаток.
    m_age.setHorizontalPolicy(QSizePolicy::Fixed);
    m_age.setVerticalPolicy(QSizePolicy::Fixed);
    m_age.setPlaceholderText("лет");
    m_age.setValidator(new QIntValidator(0, 130, &m_age));   // родитель = m_age (ЛР2)
    auto *ageRow = new QHBoxLayout();
    ageRow->setContentsMargins(0, 0, 0, 0);
    ageRow->addWidget(&m_age);
    ageRow->addStretch();                    // <- демонстрация addStretch в форме
    m_formLayout->addRow(QStringLiteral("&Возраст:"), ageRow);

    // Страна - комбобокс, тянется вширь.
    m_country = new QComboBox(this);
    m_country->addItems({"Россия", "Беларусь", "Казахстан", "Другая"});
    m_country->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_formLayout->addRow(QStringLiteral("&Страна:"), m_country);

    // Описание - многострочник, тянется и вширь, и ввысь: именно оно забирает
    // свободное вертикальное место при растяжении окна (адаптивность по высоте).
    m_description.setHorizontalPolicy(QSizePolicy::Expanding);
    m_description.setVerticalPolicy(QSizePolicy::Expanding);
    m_description.setPlaceholderText("Расскажите о себе...");
    m_formLayout->addRow(QStringLiteral("&Описание:"), &m_description);

    // Согласие - чекбокс, фиксирован по обеим осям.
    m_agree = new QCheckBox(QStringLiteral("Я согласен с условиями"), this);
    m_agree->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_formLayout->addRow(QString(), m_agree);   // пустая метка = сдвиг вправо

    // Регистрируем поля для дампа.
    m_trackedFields = { &m_name, &m_email, &m_age, m_country,
                        &m_description, m_agree };

    // Панель режимов адаптивности: кнопки слева, свободное место справа
    // (addStretch прижимаем их к левому краю).
    auto *modeRow = new QHBoxLayout();
    auto *btnCompact = new QPushButton(QStringLiteral("Компактный"), this);
    auto *btnComfort = new QPushButton(QStringLiteral("Развёрнутый"), this);
    auto *btnDesc    = new QPushButton(QStringLiteral("Описание: тянуть/фикс."), this);
    auto *btnAge     = new QPushButton(QStringLiteral("Возраст: фикс./тянуть"), this);
    auto *btnPol     = new QPushButton(QStringLiteral("Дамп политик"), this);
    auto *btnSize    = new QPushButton(QStringLiteral("Дамп размеров"), this);
    modeRow->addWidget(btnCompact);
    modeRow->addWidget(btnComfort);
    modeRow->addWidget(btnDesc);
    modeRow->addWidget(btnAge);
    modeRow->addWidget(btnPol);
    modeRow->addWidget(btnSize);
    modeRow->addStretch();                    // <- вторая демонстрация addStretch
    m_rootLayout->addLayout(modeRow);

    // Панель действий: свободное место слева, кнопки OK/Отмена прижаты вправо.
    auto *actionRow = new QHBoxLayout();
    auto *btnOk     = new QPushButton(QStringLiteral("OK"), this);
    auto *btnCancel = new QPushButton(QStringLiteral("Отмена"), this);
    actionRow->addStretch();                  // <- третья демонстрация addStretch
    actionRow->addWidget(btnOk);
    actionRow->addWidget(btnCancel);
    m_rootLayout->addLayout(actionRow);

    // Соединения (указатели на методы, контекст = this - правила ЛР1/ЛР3).
    connect(btnCompact, &QPushButton::clicked, this,
            &FormWindow::setCompactMode);
    connect(btnComfort, &QPushButton::clicked, this,
            &FormWindow::setComfortableMode);
    connect(btnDesc,    &QPushButton::clicked, this,
            &FormWindow::toggleDescriptionPolicy);
    connect(btnAge,     &QPushButton::clicked, this,
            &FormWindow::toggleAgePolicy);
    connect(btnPol,     &QPushButton::clicked, this,
            &FormWindow::dumpSizePolicies);
    connect(btnSize,    &QPushButton::clicked, this, &FormWindow::dumpSizes);
    connect(btnOk,      &QPushButton::clicked, this, &FormWindow::onAccept);
    connect(btnCancel,  &QPushButton::clicked, this, &FormWindow::onReject);
}

void FormWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);   // сначала базовое поведение
    qDebug() << "[RESIZE] окно ->" << event->size().width() << "x"
             << event->size().height()
             << "| описание:" << m_description.width() << "x"
             << m_description.height();
    // Поля сами печатают свой [RESIZE] (adaptivefield.cpp); здесь логируем
    // размер окна и размер растягиваемого описания для сопоставления.
}

void FormWindow::setCompactMode()
{
    m_rootLayout->setContentsMargins(8, 8, 8, 8);
    m_rootLayout->setSpacing(4);
    qDebug() << "[MARGIN] компактный: margins=8, spacing=4";
}

void FormWindow::setComfortableMode()
{
    m_rootLayout->setContentsMargins(24, 24, 24, 24);
    m_rootLayout->setSpacing(12);
    qDebug() << "[MARGIN] развёрнутый: margins=24, spacing=12";
}

void FormWindow::toggleDescriptionPolicy()
{
    m_descriptionExpanding = !m_descriptionExpanding;
    m_description.setVerticalPolicy(
        m_descriptionExpanding ? QSizePolicy::Expanding : QSizePolicy::Fixed);
    qDebug() << "[TOGGLE] описание вертикально ->"
             << (m_descriptionExpanding ? "Expanding" : "Fixed");
    // Эффект виден сразу: при Fixed окно перестанет вытягивать форму по высоте,
    // при Expanding - снова начнёт (см. [RESIZE] описания при растяжении).
}

void FormWindow::toggleAgePolicy()
{
    m_ageExpanding = !m_ageExpanding;
    m_age.setHorizontalPolicy(
        m_ageExpanding ? QSizePolicy::Expanding : QSizePolicy::Fixed);
    qDebug() << "[TOGGLE] возраст горизонтально ->"
             << (m_ageExpanding ? "Expanding" : "Fixed");
    // При Expanding возраст начнёт тянуться вширь вместе с именем/email;
    // при Fixed - вернёмся к sizeHint (пружина в ageRow заберёт остаток).
}

QString FormWindow::policyName(QSizePolicy::Policy p)
{
    // Человекочитаемое имя фундаментального флага политики.
    switch (p) {
    case QSizePolicy::Fixed:            return "Fixed";
    case QSizePolicy::Minimum:          return "Minimum";
    case QSizePolicy::Maximum:          return "Maximum";
    case QSizePolicy::Preferred:        return "Preferred";
    case QSizePolicy::Expanding:        return "Expanding";
    case QSizePolicy::MinimumExpanding: return "MinimumExpanding";
    case QSizePolicy::Ignored:          return "Ignored";
    default:                            return "Other";
    }
}

void FormWindow::dumpSizePolicies()
{
    qDebug() << "===== ДАМП ПОЛИТИК =====";
    for (QWidget *w : m_trackedFields) {
        const QSizePolicy sp = w->sizePolicy();
        qDebug().noquote() << "  " << w->metaObject()->className()
                           << " horiz=" << policyName(sp.horizontalPolicy())
                           << " vert="  << policyName(sp.verticalPolicy());
    }
    qDebug() << "========================";
}

void FormWindow::dumpSizes()
{
    qDebug() << "===== ДАМП РАЗМЕРОВ (текущий | sizeHint | minHint) =====";
    for (QWidget *w : m_trackedFields) {
        qDebug().noquote() << "  " << w->metaObject()->className()
                           << " cur="  << w->width() << "x" << w->height()
                           << " hint=" << w->sizeHint().width() << "x"
                           << w->sizeHint().height()
                           << " min="  << w->minimumSizeHint().width() << "x"
                           << w->minimumSizeHint().height();
    }
    qDebug() << "=========================================================";
}

void FormWindow::onAccept()
{
    qDebug() << "[ACTION] OK: имя=" << m_name.text()
             << " email=" << m_email.text()
             << " возраст=" << m_age.text()
             << " страна=" << m_country->currentText()
             << " согласие=" << m_agree->isChecked();
    close();
}

void FormWindow::onReject()
{
    qDebug() << "[ACTION] Отмена";
    close();
}
