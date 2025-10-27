#ifndef CBUILDINDIG_H
#define CBUILDINDIG_H

#include <QDialog>
#include <QtWidgets>
#include <QtPrintSupport/QPageSetupDialog>  // 添加必要的頭檔

class CBuildinDig : public QDialog
{
    Q_OBJECT

public:
    CBuildinDig(QWidget *parent = nullptr);
    ~CBuildinDig();

private slots:
    void doPushBtn();  // 所有按鈕共用的槽函數
    void setTextColor();  // 新增的設定文字顏色槽函數

private:
    QTextEdit*   displayTextEdit;
    QPushButton* colorPushBtn;
    QPushButton* textColorPushBtn;  // 新增的文字顏色設定按鈕
    QPushButton* errorPushBtn;
    QPushButton* filePushBtn;
    QPushButton* fontPushBtn;
    QPushButton* inputPushBtn;
    QPushButton* pagePushBtn;
    QPushButton* progressPushBtn;
    QPushButton* printPushBtn;
};

#endif // CBUILDINDIG_H
