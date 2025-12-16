#pragma once

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

namespace Lab42 {

    public ref class SecondWindow : public Form
    {
    public:
        SecondWindow();

        void UpdateDataGridView(List<String^>^ list);

    private:
        DataGridView^ dataGridView1;
        List<String^>^ NamesList;

        void InitializeComponent();
        void OnClose(Object^ sender, FormClosingEventArgs^ e);

        void OnPreviewKeyDown(Object^ sender, PreviewKeyDownEventArgs^ e);

        void OnCellValueChanged(Object^ sender, DataGridViewCellEventArgs^ e);
    };

}
