#include "MyPushButton.h"
#include <QDebug>

MyPushButton::MyPushButton(QWidget *parent) : QPushButton(parent)
{
    m_iconSide = 15;
}

MyPushButton::~MyPushButton()
{
}

void MyPushButton::setMyIconType(const IconType iconType)
{
    m_iconType = iconType;
}

void MyPushButton::setMyIconSource(const QString &source)
{
    switch (m_iconType)
    {
    case FontType:
        m_textIcon = source;
        break;
    case ImageType:
        m_imageIcon = source;
        break;
    }
}

void MyPushButton::setMyIconSide(const int &side)
{
    m_iconSide = side;
}

// void MyPushButton::setMyText(const QString &text){
//     m_strText=text;
// }

void MyPushButton::showIconContent()
{
    if (m_iconType == FontType)
    {
       // if (isFontDatabaseInit)
        {
            QFont font;
            font.setFamily("Font Awesome 5 Free Solid");
            font.setPixelSize(m_iconSide < 0 ? 15 : m_iconSide);
            //LOG_DEBUG << "side=" << m_iconSide;
            this->setFont(font);
            this->setText(m_textIcon);
        }
       // else
        {
            qWarning() << "请载入font awesome";
        }
    }
    else if (m_iconType == ImageType)
    {
        QIcon icon = QIcon(m_imageIcon);
        this->setIcon(icon);
        this->setMyIconSide(m_iconSide);
        //        this->setText(m_strText);
    }
}

void MyPushButton::setBorderStyle(float pixel)
{
    this->setStyleSheet(this->styleSheet() + "MyPushButton{border:" + QString::number(pixel) + "px;}");
}

void MyPushButton::setBackgroundStyle(const bool &isTransparent, const QString &color)
{
    if (isTransparent)
    {
        this->setStyleSheet(this->styleSheet() + "MyPushButton{background-color:transparent;}");
    }
    else if (color != NULL)
    {
        this->setStyleSheet(this->styleSheet() + "MyPushButton{background-color:" + color + ";}");
    }
    else
    {
        qWarning() << "没有设置背景颜色参数";
    }
}

void MyPushButton::setFontColor(const QString &color)
{
    //LOG_DEBUG << "color:" << color;
    this->setStyleSheet(this->styleSheet() + "MyPushButton{color:" + color + ";}");
}

void MyPushButton::setFontSize(const int &size)
{
    this->setStyleSheet(this->styleSheet() + "MyPushButton{font-size:" + QString::number(size) + "px;}");
}

void MyPushButton::setHoverCursor(const Qt::CursorShape &shape)
{
    this->setCursor(shape);
}

void MyPushButton::setHoverBorderStyle(float pixel)
{
    this->setStyleSheet(this->styleSheet() + "MyPushButton:hover{border:" + QString::number(pixel) + "px;}");
}

void MyPushButton::setHoverBackgroundStyle(const bool &isTransparent, const QString &color)
{
    if (isTransparent)
    {
        this->setStyleSheet(this->styleSheet() + "MyPushButton:hover{background-color:transparent;}");
    }
    else if (color != NULL)
    {
        this->setStyleSheet(this->styleSheet() + "MyPushButton:hover{background-color:" + color + ";}");
    }
    else
    {
        qWarning() << "没有设置hover背景颜色参数";
    }
}

void MyPushButton::setHoverFontColor(const QString &color)
{
    this->setStyleSheet(this->styleSheet() + "MyPushButton:hover{color:" + color + ";}");
}

void MyPushButton::setHoverFontSize(const int &size)
{
    this->setStyleSheet(this->styleSheet() + "MyPushButton:hover{font-size:" + QString::number(size) + "px;}");
}

void MyPushButton::cleanAllStyle()
{
    this->setStyleSheet("");
}
