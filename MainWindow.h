#pragma once
#include "SecondWindow.h"

namespace Lab42 {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    public ref class MainWindow : public Form
    {
    public:
        MainWindow();

    private:
        // Элементы UI
        TextBox^ textBoxName;
        TextBox^ textBoxSurname;

        Button^ btnAdd;
        Button^ btnShow;
        Button^ btnSave;
        Button^ btnLoad;

        Label^ lblName;
        Label^ lblSurname;

        TableLayoutPanel^ layoutButtons;
        TableLayoutPanel^ layoutInputs;

        // Данные
        List<String^>^ namesList = gcnew List<String^>();
        SecondWindow^ secondWindow = gcnew SecondWindow();

        // Методы
        void InitializeComponent(void);
        void SaveData();
        void LoadData();

        // Обработчики
        void button1_Click(Object^ sender, EventArgs^ e);
        void button2_Click(Object^ sender, EventArgs^ e);
        void button3_Click(Object^ sender, EventArgs^ e);
        void button4_Click(Object^ sender, EventArgs^ e);
    };

}
