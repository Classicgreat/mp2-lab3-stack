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

	public ref class GraphicsForm : public Form
	{
	private:
		array<PointF>^ points;
		Pen^ pen;

	public:

		GraphicsForm(array<PointF>^ pts)
		{
			points = pts;
			Width = 600;
			Height = 400;
			Text = "График";
			DoubleBuffered = true;

			Paint += gcnew PaintEventHandler(this, &GraphicsForm::OnPaint);
			FormClosing += gcnew FormClosingEventHandler(this, &GraphicsForm::OnClosing);
		}

		void SetData(array<PointF>^ pts)
		{
			points = pts;
			Invalidate();   // просим систему перерисовать окно
		}

	private:
		void OnPaint(Object^ sender, PaintEventArgs^ e)
		{
			Graphics^ g = e->Graphics;
			g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

			int margin = 40; // отступы от краёв окна
			int plotW = ClientSize.Width - 2 * margin;
			int plotH = ClientSize.Height - 2 * margin;

			// Найдём диапазон данных
			float minX = points[0].X, maxX = points[0].X;
			float minY = points[0].Y, maxY = points[0].Y;
			for each (PointF p in points)
			{
				if (p.X < minX) minX = p.X;
				if (p.X > maxX) maxX = p.X;
				if (p.Y < minY) minY = p.Y;
				if (p.Y > maxY) maxY = p.Y;
			}
			if (maxX == minX) maxX = minX + 1;
			if (maxY == minY) maxY = minY + 1;

			// Оси
			Pen^ axisPen = gcnew Pen(Color::Gray, 1);
			g->DrawLine(axisPen, margin, ClientSize.Height - margin,
				ClientSize.Width - margin, ClientSize.Height - margin);
			g->DrawLine(axisPen, margin, margin,
				margin, ClientSize.Height - margin);
			delete axisPen;

			if (points->Length < 2) return;

			// Переводим данные в экранные координаты
			// (Y экрана растёт вниз, поэтому инвертируем)
			array<PointF>^ screen = gcnew array<PointF>(points->Length);
			for (int i = 0; i < points->Length; i++)
			{
				screen[i].X = margin + (points[i].X - minX) / (maxX - minX) * plotW;
				screen[i].Y = ClientSize.Height - margin
					- (points[i].Y - minY) / (maxY - minY) * plotH;
			}

			pen = gcnew Pen(Color::Blue, 2);
			g->DrawLines(pen, screen);   // ломаная через все точки
			delete pen;
		}
		void OnClosing(Object^ sender, FormClosingEventArgs^ e)
		{
			e->Cancel = true;
			Hide();
		}
	};

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
		GraphicsForm^ gf = gcnew GraphicsForm();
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
		//Pen^ p = gcnew Pen(Color::Red, 10);
		//Graphics g = e.Graphics;
		//gr->DrawLine(p, 20, 20, 30, 300);
			int n = 100;
			array<PointF>^ pts = gcnew array<PointF>(n);
			for (int i = 0; i < n; i++)
			{
				float x = i * 0.1f;
				pts[i] = PointF(x, (float)Math::Sin(x));
			}

			if (gf == nullptr)
				gf = gcnew GraphicsForm(pts);
			gf->Show();

		gf->Show();
	}

	private: System::Void addPeremButton_Click(System::Object^ sender, EventArgs^ e)
	{
		int y = addButton->Location.Y;

		TextBox^ nameBox = gcnew TextBox();
		nameBox->Name = "nameBox" + rowY;
		nameBox->Location = Point(10, y);
		nameBox->Size = System::Drawing::Size(100, 20);

		TextBox^ valueBox = gcnew TextBox();
		valueBox->Name = "valueBox" + rowY;
		valueBox->Location = Point(115, y);
		valueBox->Size = System::Drawing::Size(100, 20);

		Button^ okButton = gcnew Button();
		okButton->Text = "ok";
		okButton->Location = Point(220, y);
		okButton->Size = System::Drawing::Size(35, 25);

		array<TextBox^>^ pair = gcnew array<TextBox^>(2);
		pair[0] = nameBox;
		pair[1] = valueBox;
		okButton->Tag = pair;

		okButton->Click += gcnew EventHandler(this, &MyForm::okButton_Click);

		this->Controls->Add(nameBox);
		this->Controls->Add(valueBox);
		this->Controls->Add(okButton);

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
