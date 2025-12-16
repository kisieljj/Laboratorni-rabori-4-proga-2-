#include "MainWindow.h"


using namespace System;
using namespace System::Windows::Forms;
using namespace Lab42;

[STAThreadAttribute]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew MainWindow);
    return 0;
}