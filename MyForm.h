#pragma once
#include "include\calculator.h"
#include <msclr/marshal_cppstd.h>

namespace CppWinForm1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void) : c(new Calculator())
		{
			InitializeComponent();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm()
		{
			delete c;
			if (components)
			{
				delete components;
			}
		}
		//!MyForm() { delete c; }

	private: System::Windows::Forms::Button^ equals;
	private: System::Windows::Forms::TextBox^ math_str_input;
	private: System::Windows::Forms::Label^ result;
	private: System::Windows::Forms::Button^ addButton;

	private: System::Windows::Forms::Label^ label1;
	private:
		Calculator* c;
		int rowY = 10;

		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->equals = (gcnew System::Windows::Forms::Button());
			this->math_str_input = (gcnew System::Windows::Forms::TextBox());
			this->result = (gcnew System::Windows::Forms::Label());
			this->addButton = (gcnew System::Windows::Forms::Button());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// equals
			// 
			this->equals->Cursor = System::Windows::Forms::Cursors::Hand;
			this->equals->Location = System::Drawing::Point(268, 38);
			this->equals->Name = L"equals";
			this->equals->Size = System::Drawing::Size(39, 20);
			this->equals->TabIndex = 0;
			this->equals->Text = L"=";
			this->equals->UseVisualStyleBackColor = true;
			this->equals->Click += gcnew System::EventHandler(this, &MyForm::equals_Click);
			// 
			// math_str_input
			// 
			this->math_str_input->Location = System::Drawing::Point(12, 38);
			this->math_str_input->Name = L"math_str_input";
			this->math_str_input->Size = System::Drawing::Size(247, 20);
			this->math_str_input->TabIndex = 1;
			this->math_str_input->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MyForm::math_str_input_KeyPress);
			// 
			// result
			// 
			this->result->AutoSize = true;
			this->result->BackColor = System::Drawing::SystemColors::ControlText;
			this->result->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->result->Location = System::Drawing::Point(12, 9);
			this->result->Name = L"result";
			this->result->Size = System::Drawing::Size(0, 13);
			this->result->TabIndex = 2;
			// 
			// addButton
			// 
			this->addButton->Location = System::Drawing::Point(15, 64);
			this->addButton->Name = L"addButton";
			this->addButton->Size = System::Drawing::Size(75, 23);
			this->addButton->TabIndex = 3;
			this->addButton->Text = L"+ Perem";
			this->addButton->UseVisualStyleBackColor = true;
			this->addButton->Click += gcnew System::EventHandler(this, &MyForm::addPeremButton_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->BackColor = System::Drawing::SystemColors::ControlText;
			this->label1->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label1->Location = System::Drawing::Point(12, 22);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(0, 13);
			this->label1->TabIndex = 2;
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(319, 135);
			this->Controls->Add(this->addButton);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->result);
			this->Controls->Add(this->math_str_input);
			this->Controls->Add(this->equals);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	void show_result() {
		TextBox^ tb = dynamic_cast<TextBox^>(math_str_input);
		if (tb != nullptr)
		{
			std::string math_str = msclr::interop::marshal_as<std::string>(tb->Text);
			std::string text;
			try {
				double res = c->eval(math_str);
				text = std::to_string(res);
			}
			catch (...) {
				text = "err";
			}
			result->Text = gcnew System::String(text.c_str());
		}
	}
	private: System::Void math_str_input_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e) {
		if (e->KeyChar == (char)13)
		{
			show_result();
		}
	}
	private: System::Void equals_Click(System::Object^ sender, System::EventArgs^ e) {
		show_result();
	}

	private: System::Void addPeremButton_Click(System::Object^ sender, EventArgs^ e)
	{
		int y = addButton->Location.Y;   // строка, где сейчас стоит кнопка

		// Поле для имени переменной
		TextBox^ nameBox = gcnew TextBox();
		nameBox->Name = "nameBox" + rowY;
		nameBox->Location = Point(10, y);
		//nameBox->Size = Size(100, 20);

		// Поле для значения — горизонтально справа от первого
		TextBox^ valueBox = gcnew TextBox();
		valueBox->Name = "valueBox" + rowY;
		valueBox->Location = Point(115, y);
		//valueBox->Size = Size(100, 20);

		// Кнопка-галочка справа от полей
		Button^ okButton = gcnew Button();
		okButton->Text = "ok";
		okButton->Location = Point(220, y);
		//okButton->Size = Size(35, 25);

		// Каждой галочке передаём СВОЮ пару полей через Tag
		array<TextBox^>^ pair = gcnew array<TextBox^>(2);
		pair[0] = nameBox;
		pair[1] = valueBox;
		okButton->Tag = pair;

		okButton->Click += gcnew EventHandler(this, &MyForm::okButton_Click);

		this->Controls->Add(nameBox);
		this->Controls->Add(valueBox);
		this->Controls->Add(okButton);

		// Смещаем кнопку спавна ниже — следующая строка появится там
		addButton->Location = Point(addButton->Location.X, y + 30);
		rowY = y + 30;
	}

	private: System::Void okButton_Click(System::Object^ sender, EventArgs^ e)
		   {
			   Button^ ok = dynamic_cast<Button^>(sender);
			   array<TextBox^>^ pair = dynamic_cast<array<TextBox^>^>(ok->Tag);
			   if (pair == nullptr) return;

			   String^ name = pair[0]->Text->Trim();
			   String^ value = pair[1]->Text->Trim();

			   if (name->Length == 0)
			   {
				   MessageBox::Show("Введите имя переменной");
				   return;
			   }

			   double num;
			   if (!Double::TryParse(value, System::Globalization::NumberStyles::Any,
				   System::Globalization::CultureInfo::InvariantCulture, num))
			   {
				   MessageBox::Show("Введите корректное число");
				   return;
			   }

			   c->SetVar(msclr::interop::marshal_as<std::string>(name), num);
		   }

};
}
