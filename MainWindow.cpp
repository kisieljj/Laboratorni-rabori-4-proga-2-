#include "MainWindow.h"

using namespace Lab42;
using namespace System;
using namespace System::IO;

MainWindow::MainWindow()
{
    InitializeComponent();
}

// ----------------------------------------------------------
// Сохранение
// ----------------------------------------------------------
void MainWindow::SaveData()
{
    SaveFileDialog^ sfd = gcnew SaveFileDialog();
    sfd->Filter = "Текстовые файлы (*.txt)|*.txt";

    if (sfd->ShowDialog() == System::Windows::Forms::DialogResult::OK)
    {
        StreamWriter^ sw = gcnew StreamWriter(sfd->FileName);
        for each(String ^ s in namesList)
            sw->WriteLine(s);
        sw->Close();
    }
}

// ----------------------------------------------------------
// Загрузка
// ----------------------------------------------------------
void MainWindow::LoadData()
{
    OpenFileDialog^ ofd = gcnew OpenFileDialog();
    ofd->Filter = "Текстовые файлы (*.txt)|*.txt";

    if (ofd->ShowDialog() == System::Windows::Forms::DialogResult::OK)
    {
        namesList->Clear();

        StreamReader^ sr = gcnew StreamReader(ofd->FileName);
        while (!sr->EndOfStream)
            namesList->Add(sr->ReadLine());
        sr->Close();

        secondWindow->UpdateDataGridView(namesList);
        secondWindow->Show();
    }
}

// ----------------------------------------------------------
// UI
// ----------------------------------------------------------
void MainWindow::InitializeComponent(void)
{
    textBoxName = gcnew TextBox();
    textBoxSurname = gcnew TextBox();

    btnAdd = gcnew Button();
    btnShow = gcnew Button();
    btnSave = gcnew Button();
    btnLoad = gcnew Button();

    lblName = gcnew Label();
    lblSurname = gcnew Label();

    layoutButtons = gcnew TableLayoutPanel();
    layoutInputs = gcnew TableLayoutPanel();

    // Окно
    this->ClientSize = System::Drawing::Size(600, 300);
    this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
    this->Text = L"MainWindow";

    // ------------------------------------------------------
    // Панель кнопок
    // ------------------------------------------------------
    layoutButtons->RowCount = 1;
    layoutButtons->ColumnCount = 4;
    layoutButtons->Dock = DockStyle::Top;
    layoutButtons->Height = 80;

    layoutButtons->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
    layoutButtons->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
    layoutButtons->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
    layoutButtons->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));

    btnAdd->Text = L"Добавить";
    btnShow->Text = L"Показать";
    btnSave->Text = L"Сохранить";
    btnLoad->Text = L"Загрузить";

    btnAdd->Dock = DockStyle::Fill;
    btnShow->Dock = DockStyle::Fill;
    btnSave->Dock = DockStyle::Fill;
    btnLoad->Dock = DockStyle::Fill;

    btnAdd->Click += gcnew EventHandler(this, &MainWindow::button1_Click);
    btnShow->Click += gcnew EventHandler(this, &MainWindow::button2_Click);
    btnSave->Click += gcnew EventHandler(this, &MainWindow::button3_Click);
    btnLoad->Click += gcnew EventHandler(this, &MainWindow::button4_Click);

    layoutButtons->Controls->Add(btnAdd, 0, 0);
    layoutButtons->Controls->Add(btnShow, 1, 0);
    layoutButtons->Controls->Add(btnSave, 2, 0);
    layoutButtons->Controls->Add(btnLoad, 3, 0);

    // ------------------------------------------------------
    // Панель ввода
    // ------------------------------------------------------
    layoutInputs->Dock = DockStyle::Top;
    layoutInputs->RowCount = 2;
    layoutInputs->ColumnCount = 2;
    layoutInputs->Height = 100;

    layoutInputs->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 30));
    layoutInputs->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 70));

    lblSurname->Text = L"Фамилия:";
    lblName->Text = L"Имя:";

    lblSurname->Dock = DockStyle::Fill;
    lblName->Dock = DockStyle::Fill;

    textBoxSurname->Dock = DockStyle::Fill;
    textBoxName->Dock = DockStyle::Fill;

    layoutInputs->Controls->Add(lblSurname, 0, 0);
    layoutInputs->Controls->Add(textBoxSurname, 1, 0);
    layoutInputs->Controls->Add(lblName, 0, 1);
    layoutInputs->Controls->Add(textBoxName, 1, 1);

 
    this->Controls->Add(layoutInputs);
    this->Controls->Add(layoutButtons);

    this->ResumeLayout(false);
}

// ------------------------------------------------------
// ЛОГИКА КНОПОК
// ------------------------------------------------------
void MainWindow::button1_Click(Object^ sender, EventArgs^ e)
{
    if (textBoxName->Text->Length == 0 || textBoxSurname->Text->Length == 0)
    {
        MessageBox::Show("Заполните оба поля.");
        return;
    }

    namesList->Add(textBoxSurname->Text + " " + textBoxName->Text);
    secondWindow->UpdateDataGridView(namesList);
}

void MainWindow::button2_Click(Object^ sender, EventArgs^ e)
{
    secondWindow->UpdateDataGridView(namesList);

    if (!secondWindow->Visible)
        secondWindow->Show();
    else
        secondWindow->Hide();
}

void MainWindow::button3_Click(Object^ sender, EventArgs^ e)
{
    SaveData();
}

void MainWindow::button4_Click(Object^ sender, EventArgs^ e)
{
    LoadData();
}
