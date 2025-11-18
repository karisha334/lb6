#include <vector> // Підключаємо вектори (динамічні масиви)
#include <cstdlib> // Для рандому
#pragma once

namespace LabArray {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			// Початкові налаштування
			textBoxSize->Text = "10"; // За замовчуванням 10 елементів

			// Налаштування таблиці, щоб не було зайвих заголовків збоку
			dataGridView1->RowHeadersVisible = false;
			dataGridView1->AllowUserToAddRows = false;
		}

	protected:
		~MyForm()
		{
			if (components) delete components;
		}

	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ textBoxSize;
	private: System::Windows::Forms::Button^ buttonCalc;
	private: System::Windows::Forms::DataGridView^ dataGridView1;

	private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->label1 = (gcnew System::Windows::Forms::Label());
			   this->textBoxSize = (gcnew System::Windows::Forms::TextBox());
			   this->buttonCalc = (gcnew System::Windows::Forms::Button());
			   this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			   this->SuspendLayout();

			   // 
			   // label1
			   // 
			   this->label1->AutoSize = true;
			   this->label1->Location = System::Drawing::Point(30, 30);
			   this->label1->Name = L"label1";
			   this->label1->Size = System::Drawing::Size(100, 16);
			   this->label1->TabIndex = 0;
			   this->label1->Text = L"Розмір масиву:";

			   // 
			   // textBoxSize
			   // 
			   this->textBoxSize->Location = System::Drawing::Point(140, 27);
			   this->textBoxSize->Name = L"textBoxSize";
			   this->textBoxSize->Size = System::Drawing::Size(60, 22);
			   this->textBoxSize->TabIndex = 1;

			   // 
			   // buttonCalc
			   // 
			   this->buttonCalc->Location = System::Drawing::Point(220, 23);
			   this->buttonCalc->Name = L"buttonCalc";
			   this->buttonCalc->Size = System::Drawing::Size(100, 30);
			   this->buttonCalc->TabIndex = 2;
			   this->buttonCalc->Text = L"Обчислити";
			   this->buttonCalc->UseVisualStyleBackColor = true;
			   this->buttonCalc->Click += gcnew System::EventHandler(this, &MyForm::buttonCalc_Click);

			   // 
			   // dataGridView1
			   // 
			   this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dataGridView1->Location = System::Drawing::Point(30, 80);
			   this->dataGridView1->Name = L"dataGridView1";
			   this->dataGridView1->RowHeadersWidth = 51;
			   this->dataGridView1->Size = System::Drawing::Size(500, 100); // Широка таблиця для масиву
			   this->dataGridView1->TabIndex = 3;

			   // 
			   // MyForm
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(600, 250);
			   this->Controls->Add(this->dataGridView1);
			   this->Controls->Add(this->buttonCalc);
			   this->Controls->Add(this->textBoxSize);
			   this->Controls->Add(this->label1);
			   this->Name = L"MyForm";
			   this->Text = L"Завдання 7: Сума додатних";
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

		   // --- ОСНОВНА ЛОГІКА ПРОГРАМИ ---
	private: System::Void buttonCalc_Click(System::Object^ sender, System::EventArgs^ e) {
		// 1. Зчитуємо розмір масиву
		int n;
		try {
			n = Convert::ToInt32(textBoxSize->Text);
		}
		catch (Exception^ ex) {
			MessageBox::Show("Введіть коректне число!", "Помилка");
			return;
		}

		if (n <= 0) {
			MessageBox::Show("Розмір має бути більше 0", "Помилка");
			return;
		}

		// 2. Створюємо генератор випадкових чисел
		Random^ rand = gcnew Random();

		// 3. Очищаємо та налаштовуємо таблицю
		dataGridView1->Rows->Clear();
		dataGridView1->Columns->Clear();

		// Створюємо n стовпців (бо масив одновимірний, покажемо його в рядок)
		dataGridView1->ColumnCount = n;

		// Додаємо один рядок, куди запишемо числа
		dataGridView1->Rows->Add();

		// Вектор для зберігання чисел
		std::vector<int> arr;
		int sumPositive = 0; // Тут буде сума додатних

		// 4. Цикл: заповнюємо масив і рахуємо суму
		for (int i = 0; i < n; i++) {
			// Генеруємо число від -50 до 50 (щоб були і мінуси, і плюси)
			int num = rand->Next(-50, 51);

			arr.push_back(num); // Записуємо у вектор

			// Виводимо у таблицю
			dataGridView1->Rows[0]->Cells[i]->Value = num;
			// Підписуємо номер елемента у шапці таблиці
			dataGridView1->Columns[i]->Name = Convert::ToString(i);
			dataGridView1->Columns[i]->Width = 40; // Робимо стовпці вужчими

			// --- УМОВА ЗАВДАННЯ 7 ---
			// "Підрахувати суму додатних елементів"
			if (num > 0) {
				sumPositive += num;
				// Для краси можна підсвітити додатні числа зеленим
				dataGridView1->Rows[0]->Cells[i]->Style->BackColor = Color::LightGreen;
			}
		}

		// 5. Виводимо результат
		MessageBox::Show("Сума додатних елементів: " + sumPositive, "Результат");
	}
	};
}