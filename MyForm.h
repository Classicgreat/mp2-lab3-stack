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
			Invalidate();
		}

	private:
		void OnPaint(Object^ sender, PaintEventArgs^ e)
		{
			if (points == nullptr || points->Length == 0) return;

			Graphics^ g = e->Graphics;
			g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

			const float margin = 40.0f;
			const float cw = (float)ClientSize.Width;
			const float ch = (float)ClientSize.Height;
			const float plotW = cw - 2.0f * margin;
			const float plotH = ch - 2.0f * margin;

			float minX = 0.0f, maxX = 0.0f, minY = 0.0f, maxY = 0.0f;
			for each (PointF p in points)
			{
				if (p.X < minX) minX = p.X;
				if (p.X > maxX) maxX = p.X;
				if (p.Y < minY) minY = p.Y;
				if (p.Y > maxY) maxY = p.Y;
			}
			if (maxX - minX < 1e-9f) { minX -= 1.0f; maxX += 1.0f; }
			if (maxY - minY < 1e-9f) { minY -= 1.0f; maxY += 1.0f; }

			const float padX = (maxX - minX) * 0.02f;
			const float padY = (maxY - minY) * 0.02f;
			const float xLo = minX - padX, xHi = maxX + padX;
			const float yLo = minY - padY, yHi = maxY + padY;

			const float sx = plotW / (xHi - xLo);
			const float ox = margin - xLo * sx;
			const float sy = -plotH / (yHi - yLo);
			const float oy = (ch - margin) - yLo * sy;

			float xStep = (xHi - xLo) / 8.0f;
			{
				float m = std::pow(10.0f, std::floor(std::log10(xStep)));
				float n = xStep / m;
				xStep = (n <= 1.5f) ? m : (n <= 3.5f) ? 2.0f * m : (n <= 7.5f) ? 5.0f * m : 10.0f * m;
			}
			float yStep = (yHi - yLo) / 8.0f;
			{
				float m = std::pow(10.0f, std::floor(std::log10(yStep)));
				float n = yStep / m;
				yStep = (n <= 1.5f) ? m : (n <= 3.5f) ? 2.0f * m : (n <= 7.5f) ? 5.0f * m : 10.0f * m;
			}

			System::Drawing::Font^ font = gcnew System::Drawing::Font("Arial", 8);
			SolidBrush^ textBrush = gcnew SolidBrush(Color::DimGray);
			Pen^ gridPen = gcnew Pen(Color::Gainsboro, 1.0f);

			for (float vx = std::ceil(xLo / xStep) * xStep; vx <= xHi + 1e-6f; vx += xStep)
			{
				float px = ox + vx * sx;
				g->DrawLine(gridPen, px, margin, px, ch - margin);
				System::String^ lbl = System::String::Format(
					System::Globalization::CultureInfo::InvariantCulture,
					"{0:0.####}", (double)vx);
				g->DrawString(lbl, font, textBrush, px - 10.0f, ch - margin + 2.0f);
			}
			for (float vy = std::ceil(yLo / yStep) * yStep; vy <= yHi + 1e-6f; vy += yStep)
			{
				float py = oy + vy * sy;
				g->DrawLine(gridPen, margin, py, cw - margin, py);
				System::String^ lbl = System::String::Format(
					System::Globalization::CultureInfo::InvariantCulture,
					"{0:0.####}", (double)vy);
				g->DrawString(lbl, font, textBrush, 2.0f, py - 6.0f);
			}
			delete gridPen;

			Pen^ axisPen = gcnew Pen(Color::Black, 1.5f);
			if (ox >= margin && ox <= cw - margin)
				g->DrawLine(axisPen, ox, margin, ox, ch - margin);
			if (oy >= margin && oy <= ch - margin)
				g->DrawLine(axisPen, margin, oy, cw - margin, oy);
			delete axisPen;
			delete textBrush;
			delete font;

			if (points->Length < 2) return;
			array<PointF>^ screenPts = gcnew array<PointF>(points->Length);
			for (int i = 0; i < points->Length; ++i)
			{
				screenPts[i].X = ox + points[i].X * sx;
				screenPts[i].Y = oy + points[i].Y * sy;
			}
			Pen^ curvePen = gcnew Pen(Color::Blue, 2.0f);
			g->DrawLines(curvePen, screenPts);
			delete curvePen;
		}

		void OnClosing(Object^ sender, FormClosingEventArgs^ e)
		{
			e->Cancel = true;
			Hide();
		}
	};

	public ref class MyForm : public System::Windows::Forms::Form
	{
		GraphicsForm^ gf = nullptr;
	public:
		MyForm(void) : c(new Calculator())
		{
			InitializeComponent();
		}

	protected:
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::Button^ equals;
	private: System::Windows::Forms::TextBox^ math_str_input;
	private: System::Windows::Forms::Label^ result;
	private: System::Windows::Forms::Button^ addButton;

	private: System::Windows::Forms::Label^ label1;

		   // --- Диапазон ---
	private: System::Windows::Forms::Label^ rangeLabel;
	private: System::Windows::Forms::ComboBox^ rangeVarCombo;
	private: System::Windows::Forms::Label^ xStartLabel;
	private: System::Windows::Forms::TextBox^ xStartBox;
	private: System::Windows::Forms::Label^ xEndLabel;
	private: System::Windows::Forms::TextBox^ xEndBox;

		   // --- Рамки ---
	private: System::Windows::Forms::GroupBox^ exprGroup;
	private: System::Windows::Forms::GroupBox^ varsGroup;
	private: System::Windows::Forms::GroupBox^ rangeGroup;

	private:
		Calculator* c;
		int rowY = 10;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->equals = (gcnew System::Windows::Forms::Button());
			this->math_str_input = (gcnew System::Windows::Forms::TextBox());
			this->result = (gcnew System::Windows::Forms::Label());
			this->addButton = (gcnew System::Windows::Forms::Button());
			this->label1 = (gcnew System::Windows::Forms::Label());

			this->rangeLabel = (gcnew System::Windows::Forms::Label());
			this->rangeVarCombo = (gcnew System::Windows::Forms::ComboBox());
			this->xStartLabel = (gcnew System::Windows::Forms::Label());
			this->xStartBox = (gcnew System::Windows::Forms::TextBox());
			this->xEndLabel = (gcnew System::Windows::Forms::Label());
			this->xEndBox = (gcnew System::Windows::Forms::TextBox());

			this->exprGroup = (gcnew System::Windows::Forms::GroupBox());
			this->varsGroup = (gcnew System::Windows::Forms::GroupBox());
			this->rangeGroup = (gcnew System::Windows::Forms::GroupBox());

			this->exprGroup->SuspendLayout();
			this->varsGroup->SuspendLayout();
			this->rangeGroup->SuspendLayout();
			this->SuspendLayout();

			// equals
			this->equals->Cursor = System::Windows::Forms::Cursors::Hand;
			this->equals->Location = System::Drawing::Point(300, 40);
			this->equals->Name = L"equals";
			this->equals->Size = System::Drawing::Size(40, 25);
			this->equals->TabIndex = 0;
			this->equals->Text = L"=";
			this->equals->UseVisualStyleBackColor = true;
			this->equals->Click += gcnew System::EventHandler(this, &MyForm::equals_Click);

			// math_str_input
			this->math_str_input->Location = System::Drawing::Point(10, 42);
			this->math_str_input->Name = L"math_str_input";
			this->math_str_input->Size = System::Drawing::Size(280, 20);
			this->math_str_input->TabIndex = 1;
			this->math_str_input->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MyForm::math_str_input_KeyPress);

			// result
			this->result->AutoSize = true;
			this->result->BackColor = System::Drawing::SystemColors::ControlText;
			this->result->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->result->Location = System::Drawing::Point(10, 22);
			this->result->Name = L"result";
			this->result->Size = System::Drawing::Size(0, 13);
			this->result->TabIndex = 2;

			// label1
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(5, 5);
			this->label1->Name = L"label1";

			// exprGroup
			this->exprGroup->Text = L"Выражение";
			this->exprGroup->Location = System::Drawing::Point(10, 5);
			this->exprGroup->Size = System::Drawing::Size(520, 75);
			this->exprGroup->TabIndex = 0;
			this->exprGroup->Controls->Add(this->label1);
			this->exprGroup->Controls->Add(this->result);
			this->exprGroup->Controls->Add(this->math_str_input);
			this->exprGroup->Controls->Add(this->equals);


			// addButton
			this->addButton->Location = System::Drawing::Point(10, 22);
			this->addButton->Name = L"addButton";
			this->addButton->Size = System::Drawing::Size(75, 23);
			this->addButton->TabIndex = 3;
			this->addButton->Text = L"+ Perem";
			this->addButton->UseVisualStyleBackColor = true;
			this->addButton->Click += gcnew System::EventHandler(this, &MyForm::addPeremButton_Click);

			// varsGroup
			this->varsGroup->Text = L"Переменные";
			this->varsGroup->Location = System::Drawing::Point(10, 85);
			this->varsGroup->Size = System::Drawing::Size(280, 200);
			this->varsGroup->TabIndex = 1;
			this->varsGroup->Controls->Add(this->addButton);


			// rangeLabel
			this->rangeLabel->AutoSize = true;
			this->rangeLabel->Location = System::Drawing::Point(10, 22);
			this->rangeLabel->Name = L"rangeLabel";
			this->rangeLabel->Text = L"Диапазон для переменной:";

			// rangeVarCombo
			this->rangeVarCombo->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->rangeVarCombo->Location = System::Drawing::Point(10, 42);
			this->rangeVarCombo->Name = L"rangeVarCombo";
			this->rangeVarCombo->Size = System::Drawing::Size(200, 21);

			// xStartLabel
			this->xStartLabel->AutoSize = true;
			this->xStartLabel->Location = System::Drawing::Point(10, 75);
			this->xStartLabel->Name = L"xStartLabel";
			this->xStartLabel->Text = L"от";

			// xStartBox
			this->xStartBox->Location = System::Drawing::Point(35, 73);
			this->xStartBox->Name = L"xStartBox";
			this->xStartBox->Size = System::Drawing::Size(60, 20);

			// xEndLabel
			this->xEndLabel->AutoSize = true;
			this->xEndLabel->Location = System::Drawing::Point(105, 75);
			this->xEndLabel->Name = L"xEndLabel";
			this->xEndLabel->Text = L"до";

			// xEndBox
			this->xEndBox->Location = System::Drawing::Point(130, 73);
			this->xEndBox->Name = L"xEndBox";
			this->xEndBox->Size = System::Drawing::Size(60, 20);

			// rangeGroup
			this->rangeGroup->Text = L"Диапазон";
			this->rangeGroup->Location = System::Drawing::Point(300, 85);
			this->rangeGroup->Size = System::Drawing::Size(230, 120);
			this->rangeGroup->TabIndex = 2;
			this->rangeGroup->Controls->Add(this->rangeLabel);
			this->rangeGroup->Controls->Add(this->rangeVarCombo);
			this->rangeGroup->Controls->Add(this->xStartLabel);
			this->rangeGroup->Controls->Add(this->xStartBox);
			this->rangeGroup->Controls->Add(this->xEndLabel);
			this->rangeGroup->Controls->Add(this->xEndBox);


			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(540, 300);
			this->Controls->Add(this->exprGroup);
			this->Controls->Add(this->varsGroup);
			this->Controls->Add(this->rangeGroup);
			this->Name = L"Calculator";
			this->Text = L"Calculator";

			this->exprGroup->ResumeLayout(false);
			this->exprGroup->PerformLayout();
			this->varsGroup->ResumeLayout(false);
			this->varsGroup->PerformLayout();
			this->rangeGroup->ResumeLayout(false);
			this->rangeGroup->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

		void show_result() {
			std::string expr = msclr::interop::marshal_as<std::string>(math_str_input->Text);

			// 1) Расчёт значения
			std::string text;
			try {
				text = std::to_string(c->eval(expr));
			}
			catch (...) {
				text = "err";
			}
			result->Text = gcnew System::String(text.c_str());

			// 2) График
			if (rangeVarCombo->SelectedIndex < 0) return;

			System::Globalization::CultureInfo^ ci =
				System::Globalization::CultureInfo::InvariantCulture;

			double xStart, xEnd;
			if (!Double::TryParse(xStartBox->Text,
				System::Globalization::NumberStyles::Any, ci, xStart) ||
				!Double::TryParse(xEndBox->Text,
					System::Globalization::NumberStyles::Any, ci, xEnd) ||
				xEnd <= xStart)
			{
				return;
			}

			std::string varStd = msclr::interop::marshal_as<std::string>(rangeVarCombo->Text);

			double oldVal = 0.0;
			bool hadOldVal = c->HasVar(varStd);
			if (hadOldVal) {
				try { oldVal = c->eval(varStd); }
				catch (...) { hadOldVal = false; }
			}

			const int N = 300;
			System::Collections::Generic::List<PointF>^ pts =
				gcnew System::Collections::Generic::List<PointF>(N);

			const double step = (xEnd - xStart) / (N - 1);
			for (int i = 0; i < N; ++i) {
				double x = xStart + step * i;
				c->SetVar(varStd, x);
				try {
					double y = c->eval(expr);
					pts->Add(PointF((float)x, (float)y));
				}
				catch (...) {
				}
			}

			if (hadOldVal) c->SetVar(varStd, oldVal);

			if (pts->Count < 2) return;

			array<PointF>^ arr = pts->ToArray();
			if (gf == nullptr) gf = gcnew GraphicsForm(arr);
			else gf->SetData(arr);
			gf->Show();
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
		const int x0 = 10;
		int y = addButton->Location.Y;

		TextBox^ nameBox = gcnew TextBox();
		nameBox->Name = "nameBox" + rowY;
		nameBox->Location = Point(x0, y);
		nameBox->Size = System::Drawing::Size(80, 20);

		TextBox^ valueBox = gcnew TextBox();
		valueBox->Name = "valueBox" + rowY;
		valueBox->Location = Point(x0 + 85, y);
		valueBox->Size = System::Drawing::Size(80, 20);

		Button^ okButton = gcnew Button();
		okButton->Text = "ok";
		okButton->Location = Point(x0 + 170, y);
		okButton->Size = System::Drawing::Size(40, 23);

		array<TextBox^>^ pair = gcnew array<TextBox^>(2);
		pair[0] = nameBox;
		pair[1] = valueBox;
		okButton->Tag = pair;

		okButton->Click += gcnew EventHandler(this, &MyForm::okButton_Click);

		varsGroup->Controls->Add(nameBox);
		varsGroup->Controls->Add(valueBox);
		varsGroup->Controls->Add(okButton);

		int newY = y + 28;
		addButton->Location = Point(x0, newY);

		int need = newY + addButton->Height + 10;
		if (need > varsGroup->Height) {
			varsGroup->Height = need;
			if (varsGroup->Bottom + 10 > this->ClientSize.Height) {
				this->ClientSize = System::Drawing::Size(
					this->ClientSize.Width,
					varsGroup->Bottom + 10);
			}
		}
		rowY += 28;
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

		std::string nameStr = msclr::interop::marshal_as<std::string>(name);
		c->SetVar(nameStr, num);

		if (!rangeVarCombo->Items->Contains(name)) {
			rangeVarCombo->Items->Add(name);
		}
		if (rangeVarCombo->SelectedIndex < 0) {
			rangeVarCombo->SelectedIndex = 0;
		}
	}
	};
}