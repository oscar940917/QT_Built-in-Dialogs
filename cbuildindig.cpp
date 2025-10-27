#include "cbuildindig.h"
#include <QColorDialog>
#include <QMessageBox>
#include <QFileDialog>
#include <QFontDialog>
#include <QInputDialog>
#include <QProgressDialog>
#include <QThread>
#include <QPrintDialog>
#include <QPageSetupDialog>
#include <QPalette>
#include <QGridLayout>
#include <QPushButton>
#include <QTextEdit>

CBuildinDig::CBuildinDig(QWidget *parent)
    : QDialog(parent)
{
    QGridLayout* gridLayout = new QGridLayout;

    displayTextEdit = new QTextEdit(QStringLiteral("QT的標準通通用對話框"));
    colorPushBtn = new QPushButton(QStringLiteral("顏色對話盒"));
    errorPushBtn = new QPushButton(QStringLiteral("錯誤訊息盒"));
    filePushBtn = new QPushButton(QStringLiteral("檔案對話盒"));
    fontPushBtn = new QPushButton(QStringLiteral("字體對話盒"));
    inputPushBtn = new QPushButton(QStringLiteral("輸入對話盒"));
    pagePushBtn = new QPushButton(QStringLiteral("頁面設定對話盒"));
    progressPushBtn = new QPushButton(QStringLiteral("進度對話盒"));
    printPushBtn = new QPushButton(QStringLiteral("列印對話盒"));
    textColorPushBtn = new QPushButton(QStringLiteral("文字顏色設定"));  // 新增的文字顏色設定按鈕，放到最後

    // 保留老師原本的按鈕佈局，並將 textColorPushBtn 按鈕放到最後一個位置
    gridLayout->addWidget(displayTextEdit, 3, 0, 3, 3);
    gridLayout->addWidget(colorPushBtn, 0, 0, 1, 1);
    gridLayout->addWidget(errorPushBtn, 0, 1, 1, 1);
    gridLayout->addWidget(filePushBtn, 0, 2, 1, 1);
    gridLayout->addWidget(fontPushBtn, 1, 0, 1, 1);
    gridLayout->addWidget(inputPushBtn, 1, 1, 1, 1);
    gridLayout->addWidget(pagePushBtn, 1, 2, 1, 1);
    gridLayout->addWidget(progressPushBtn, 2, 0, 1, 1);
    gridLayout->addWidget(printPushBtn, 2, 1, 1, 1);
    gridLayout->addWidget(textColorPushBtn, 2, 2, 1, 1);  // 設定文字顏色按鈕放在最後

    setLayout(gridLayout);
    setWindowTitle(QStringLiteral("內建對話盒展示"));
    resize(400, 300);

    // 統一連接所有按鈕的信號到同一個槽函數
    connect(colorPushBtn, &QPushButton::clicked, this, &CBuildinDig::doPushBtn);
    connect(textColorPushBtn, &QPushButton::clicked, this, &CBuildinDig::setTextColor);  // 連接到新增的文字顏色設定槽
    connect(errorPushBtn, &QPushButton::clicked, this, &CBuildinDig::doPushBtn);
    connect(filePushBtn, &QPushButton::clicked, this, &CBuildinDig::doPushBtn);
    connect(fontPushBtn, &QPushButton::clicked, this, &CBuildinDig::doPushBtn);
    connect(inputPushBtn, &QPushButton::clicked, this, &CBuildinDig::doPushBtn);
    connect(pagePushBtn, &QPushButton::clicked, this, &CBuildinDig::doPushBtn);
    connect(progressPushBtn, &QPushButton::clicked, this, &CBuildinDig::doPushBtn);
    connect(printPushBtn, &QPushButton::clicked, this, &CBuildinDig::doPushBtn);
}

// 設定文字顏色的槽
void CBuildinDig::setTextColor()
{
    QColor color = QColorDialog::getColor(displayTextEdit->textColor(), this, QStringLiteral("選擇文字顏色"));
    if (color.isValid()) {
        displayTextEdit->setTextColor(color);
    }
}

void CBuildinDig::doPushBtn()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    // 顏色對話盒
    if (btn == colorPushBtn) {
        QPalette palette = displayTextEdit->palette();
        QColor color = QColorDialog::getColor(palette.color(QPalette::Base),
                                              this,
                                              QStringLiteral("設定背景顏色"));
        if (color.isValid()) {
            palette.setColor(QPalette::Base, color);
            displayTextEdit->setPalette(palette);
        }
    }
    // 錯誤訊息盒
    else if (btn == errorPushBtn) {
        QMessageBox::critical(this, "錯誤訊息", "這是一個錯誤訊息！");
    }
    // 檔案對話盒
    else if (btn == filePushBtn) {
        QString fileName = QFileDialog::getOpenFileName(this,
                                                        QStringLiteral("開啟檔案"),
                                                        QStringLiteral(""),
                                                        tr("所有檔案 (*.*);;文本文檔 (*.txt);;XML檔 (*.xml)"));
        displayTextEdit->setText(fileName);
    }
    // 字體對話盒
    else if (btn == fontPushBtn) {
        bool ok;
        QFont font = QFontDialog::getFont(&ok, this);
        if (ok) displayTextEdit->setFont(font);
    }
    // 輸入對話盒
    else if (btn == inputPushBtn) {
        bool ok;
        QString input = QInputDialog::getText(this, "輸入對話盒", "請輸入內容：", QLineEdit::Normal, "", &ok);
        if (ok) displayTextEdit->setText(input);
    }
    // 頁面設定對話盒
    else if (btn == pagePushBtn) {
        QPageSetupDialog pageDialog(this);
        pageDialog.exec();
    }
    // 進度對話盒
    else if (btn == progressPushBtn) {
        QProgressDialog progress(tr("正在進行..."), tr("取消"), 0, 100, this);
        progress.setWindowModality(Qt::WindowModal);
        progress.setWindowTitle(tr("進度對話框"));
        progress.show();

        for (int i = 0; i <= 100; ++i) {
            progress.setValue(i);
            QThread::msleep(50);  // 模擬處理
            qDebug() << i;
            if (progress.wasCanceled()) {
                break;
            }
        }
    }
    // 列印對話盒
    else if (btn == printPushBtn) {
        QPrintDialog printDialog(this);
        printDialog.exec();
    }
}

CBuildinDig::~CBuildinDig() {}
