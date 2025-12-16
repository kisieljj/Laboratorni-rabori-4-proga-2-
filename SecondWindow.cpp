#include "SecondWindow.h"

using namespace Lab42;
using namespace System;

SecondWindow::SecondWindow()
{
    InitializeComponent();
    this->KeyPreview = true;

    this->FormClosing += gcnew FormClosingEventHandler(this, &SecondWindow::OnClose);

    this->dataGridView1->PreviewKeyDown += gcnew PreviewKeyDownEventHandler(this, &SecondWindow::OnPreviewKeyDown);

    this->dataGridView1->CellValueChanged += gcnew DataGridViewCellEventHandler(this, &SecondWindow::OnCellValueChanged);

    this->dataGridView1->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
    this->dataGridView1->MultiSelect = false;
    this->dataGridView1->AllowUserToAddRows = false;
    this->dataGridView1->ReadOnly = false;
}

void SecondWindow::UpdateDataGridView(List<String^>^ list)
{
    NamesList = list; // сохраняем ссылку на общий список

    dataGridView1->Rows->Clear();

    for each(String ^ fullName in NamesList)
    {
        array<String^>^ parts = fullName->Split(' ');
        if (parts->Length >= 2)
            dataGridView1->Rows->Add(parts[0], parts[1]); // Фамилия Имя
        else
            dataGridView1->Rows->Add(fullName, String::Empty);
    }
}

// Инициализация UI (создаётся dataGridView1)
void SecondWindow::InitializeComponent()
{
    this->dataGridView1 = gcnew DataGridView();
    this->SuspendLayout();

    // DataGridView
    this->dataGridView1->Dock = DockStyle::Fill;
    this->dataGridView1->ColumnCount = 2;
    this->dataGridView1->Columns[0]->Name = "Фамилия";
    this->dataGridView1->Columns[1]->Name = "Имя";

    // Окно
    this->ClientSize = System::Drawing::Size(600, 400);
    this->Controls->Add(this->dataGridView1);
    this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
    this->Text = L"Редактор списка";

    (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
    this->ResumeLayout(false);
}

// При попытке закрыть — скрываем
void SecondWindow::OnClose(Object^ sender, FormClosingEventArgs^ e)
{
    e->Cancel = true;
    this->Hide();
}

void SecondWindow::OnPreviewKeyDown(Object^ sender, PreviewKeyDownEventArgs^ e)
{
    if (sender != dataGridView1) return;

    if (e->KeyCode == Keys::Delete)
    {
        if (dataGridView1->SelectedRows->Count > 0)
        {
            int rowIndex = dataGridView1->SelectedRows[0]->Index;

            if (rowIndex >= 0 && rowIndex < NamesList->Count)
            {
                NamesList->RemoveAt(rowIndex);
                UpdateDataGridView(NamesList);
            }
        }
    }
}


void SecondWindow::OnCellValueChanged(Object^ sender, DataGridViewCellEventArgs^ e)
{
    if (e->RowIndex < 0 || NamesList == nullptr)
        return;

    
    Object^ cellLast = dataGridView1->Rows[e->RowIndex]->Cells[0]->Value;
    Object^ cellFirst = dataGridView1->Rows[e->RowIndex]->Cells[1]->Value;

    String^ last = (cellLast != nullptr) ? cellLast->ToString() : String::Empty;
    String^ first = (cellFirst != nullptr) ? cellFirst->ToString() : String::Empty;

   
    NamesList[e->RowIndex] = last + " " + first;
}
