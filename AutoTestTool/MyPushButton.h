#ifndef MYPUSHBUTTON_H
#define MYPUSHBUTTON_H


#include <QPushButton>
#include <QColor>

enum
{
    FontType,
    ImageType,
} typedef IconType;

class MyPushButton : public QPushButton
{
    Q_OBJECT
public:
    MyPushButton(QWidget *parent = 0);
    ~MyPushButton();

    // 以下设置关于图标
    // 设置图标方式,IconType分为文本形式和图片形式，必须设置
    void setMyIconType(const IconType iconType);
    // 设置图标。文本icon编码或者图片路径，必须设置
    void setMyIconSource(const QString &source);
    // 设置图标大小。非必须
    void setMyIconSide(const int &side);
    // 设置文本。如果图标方式是文本形式则不做修改
    //    void setMyText(const QString &text);
    // 刷新
    void showIconContent();

    // 以下设置样式，不设置就按默认显示
    // 文本图标的按钮设置文字样式会改变文本图标样式
    // 设置边界线粗细
    void setBorderStyle(float pixel);
    // 设置背景颜色，isTransparent为true则为透明
    void setBackgroundStyle(const bool &isTransparent, const QString &color);
    // 设置文本颜色
    void setFontColor(const QString &color);
    // 设置文本字体大小
    void setFontSize(const int &size);
    // 设置鼠标悬浮时鼠标样式
    void setHoverCursor(const Qt::CursorShape &shape);
    // 设置鼠标悬浮时边界线粗细
    void setHoverBorderStyle(float pixel);
    // 设置鼠标悬浮时背景颜色，isTransparent为true则为透明
    void setHoverBackgroundStyle(const bool &isTransparent, const QString &color);
    // 设置鼠标悬浮时文本颜色
    void setHoverFontColor(const QString &color);
    // 设置设置鼠标悬浮时字体大小
    void setHoverFontSize(const int &size);
    // 清空所有样式
    void cleanAllStyle();

private:
    IconType m_iconType; // 按钮图标显示类型
    QString m_textIcon;  // 文本图标编号
    QString m_imageIcon; // 图片图标路径
    //    QString m_strText;      //文本内容
    int m_iconSide; // 图片图标大小
};



#endif // MYPUSHBUTTON_H
