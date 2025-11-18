#include "MyForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // Запускаємо форму з простору імен LabArray
    LabArray::MyForm form;

    Application::Run(% form);
    return 0;
}