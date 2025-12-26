#pragma once

#include <msclr/marshal_cppstd.h>
#include "Hotel.h"
#include "Room.h"
#include "RoomForm.h"
#include "HotelDb.h"
#include <fstream>
#include <sstream>
#include <iomanip>

namespace HotelSystem {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class MainForm : public System::Windows::Forms::Form {
    private:
        Hotel* hotel;
        HotelDb* db;

        DataGridView^ dataGridView;
        Label^ labelAverage;
        Button^ buttonAdd;
        Button^ buttonDelete;
        Button^ buttonLoad;       // CSV load
        Button^ buttonSave;       // CSV save
        Button^ buttonLoadSql;    // SQL load
        Button^ buttonSaveSql;    // SQL save
        Button^ buttonSortNumber;
        Button^ buttonSortBasePrice;
        Button^ buttonSortFinalPrice;

        bool sortNumberAscending;
        bool sortBasePriceAscending;
        bool sortFinalPriceAscending;

    public:
        MainForm(void) {
            InitializeComponent();

            hotel = new Hotel();
            db = new HotelDb("hotel.db");

            if (db->init()) {
                db->loadRooms(*hotel);   // загрузка из БД при старте
            }

            UpdateSortButtonText();
            RefreshGrid();
        }

        ~MainForm() {
            if (components) {
                delete components;
            }
            delete hotel;
            delete db;
            hotel = nullptr;
            db = nullptr;
        }

    private:
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void) {
            this->dataGridView = (gcnew System::Windows::Forms::DataGridView());
            this->labelAverage = (gcnew System::Windows::Forms::Label());
            this->buttonAdd = (gcnew System::Windows::Forms::Button());
            this->buttonDelete = (gcnew System::Windows::Forms::Button());
            this->buttonLoad = (gcnew System::Windows::Forms::Button());
            this->buttonSave = (gcnew System::Windows::Forms::Button());
            this->buttonLoadSql = (gcnew System::Windows::Forms::Button());
            this->buttonSaveSql = (gcnew System::Windows::Forms::Button());
            this->buttonSortNumber = (gcnew System::Windows::Forms::Button());
            this->buttonSortBasePrice = (gcnew System::Windows::Forms::Button());
            this->buttonSortFinalPrice = (gcnew System::Windows::Forms::Button());
            this->SuspendLayout();
            //
            // dataGridView
            //
            this->dataGridView->Location = System::Drawing::Point(10, 10);
            this->dataGridView->Size = System::Drawing::Size(760, 300);
            this->dataGridView->AllowUserToAddRows = false;
            this->dataGridView->AllowUserToDeleteRows = false;
            this->dataGridView->ReadOnly = true;
            this->dataGridView->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dataGridView->MultiSelect = false;
            this->dataGridView->ColumnHeadersHeightSizeMode =
                System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dataGridView->Columns->Add("Номер", "Номер");
            this->dataGridView->Columns->Add("Тип", "Тип");
            this->dataGridView->Columns->Add("Базовая цена", "Базовая цена");
            this->dataGridView->Columns->Add("Итоговая цена", "Итоговая цена");
            this->dataGridView->Columns->Add("Скидка", "Скидка");
            for each(DataGridViewColumn ^ col in this->dataGridView->Columns) {
                col->SortMode = DataGridViewColumnSortMode::NotSortable;
            }
            //
            // labelAverage
            //
            this->labelAverage->Location = System::Drawing::Point(10, 320);
            this->labelAverage->Size = System::Drawing::Size(760, 30);
            this->labelAverage->Text = L"Средняя цена: ---";
            this->labelAverage->Font = (gcnew System::Drawing::Font(
                L"Arial", 11, System::Drawing::FontStyle::Bold));
            //
            // buttonAdd
            //
            this->buttonAdd->Location = System::Drawing::Point(10, 360);
            this->buttonAdd->Size = System::Drawing::Size(100, 30);
            this->buttonAdd->Text = L"Добавить";
            this->buttonAdd->Click += gcnew System::EventHandler(this, &MainForm::buttonAddClick);
            //
            // buttonDelete
            //
            this->buttonDelete->Location = System::Drawing::Point(120, 360);
            this->buttonDelete->Size = System::Drawing::Size(80, 30);
            this->buttonDelete->Text = L"Удалить";
            this->buttonDelete->Click += gcnew System::EventHandler(this, &MainForm::buttonDeleteClick);
            //
            // buttonLoad (CSV)
            //
            this->buttonLoad->Location = System::Drawing::Point(210, 360);
            this->buttonLoad->Size = System::Drawing::Size(100, 30);
            this->buttonLoad->Text = L"Загрузить CSV";
            this->buttonLoad->Click += gcnew System::EventHandler(this, &MainForm::buttonLoadClick);
            //
            // buttonSave (CSV)
            //
            this->buttonSave->Location = System::Drawing::Point(320, 360);
            this->buttonSave->Size = System::Drawing::Size(100, 30);
            this->buttonSave->Text = L"Сохранить CSV";
            this->buttonSave->Click += gcnew System::EventHandler(this, &MainForm::buttonSaveClick);
            //
            // buttonLoadSql
            //
            this->buttonLoadSql->Location = System::Drawing::Point(430, 360);
            this->buttonLoadSql->Size = System::Drawing::Size(110, 30);
            this->buttonLoadSql->Text = L"Загрузить SQL";
            this->buttonLoadSql->Click += gcnew System::EventHandler(this, &MainForm::buttonLoadSqlClick);
            //
            // buttonSaveSql
            //
            this->buttonSaveSql->Location = System::Drawing::Point(545, 360);
            this->buttonSaveSql->Size = System::Drawing::Size(110, 30);
            this->buttonSaveSql->Text = L"Сохранить SQL";
            this->buttonSaveSql->Click += gcnew System::EventHandler(this, &MainForm::buttonSaveSqlClick);
            //
            // sort buttons
            //
            this->buttonSortNumber->Location = System::Drawing::Point(660, 360);
            this->buttonSortNumber->Size = System::Drawing::Size(30, 30);
            this->buttonSortNumber->Text = L"№";
            this->buttonSortNumber->Click += gcnew System::EventHandler(this, &MainForm::buttonSortNumberClick);

            this->buttonSortBasePrice->Location = System::Drawing::Point(695, 360);
            this->buttonSortBasePrice->Size = System::Drawing::Size(40, 30);
            this->buttonSortBasePrice->Text = L"Баз";
            this->buttonSortBasePrice->Click += gcnew System::EventHandler(this, &MainForm::buttonSortBasePriceClick);

            this->buttonSortFinalPrice->Location = System::Drawing::Point(740, 360);
            this->buttonSortFinalPrice->Size = System::Drawing::Size(40, 30);
            this->buttonSortFinalPrice->Text = L"Итг";
            this->buttonSortFinalPrice->Click += gcnew System::EventHandler(this, &MainForm::buttonSortFinalPriceClick);

            System::Drawing::Font^ sortFont = gcnew System::Drawing::Font(L"Segoe UI Symbol", 9);
            this->buttonSortNumber->Font = sortFont;
            this->buttonSortBasePrice->Font = sortFont;
            this->buttonSortFinalPrice->Font = sortFont;
            this->buttonSortNumber->UseCompatibleTextRendering = true;
            this->buttonSortBasePrice->UseCompatibleTextRendering = true;
            this->buttonSortFinalPrice->UseCompatibleTextRendering = true;
            //
            // MainForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(800, 410);
            this->Controls->Add(this->dataGridView);
            this->Controls->Add(this->labelAverage);
            this->Controls->Add(this->buttonAdd);
            this->Controls->Add(this->buttonDelete);
            this->Controls->Add(this->buttonLoad);
            this->Controls->Add(this->buttonSave);
            this->Controls->Add(this->buttonLoadSql);
            this->Controls->Add(this->buttonSaveSql);
            this->Controls->Add(this->buttonSortNumber);
            this->Controls->Add(this->buttonSortBasePrice);
            this->Controls->Add(this->buttonSortFinalPrice);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->Text = L"Система управления отелем";
            this->ResumeLayout(false);

            sortNumberAscending = true;
            sortBasePriceAscending = true;
            sortFinalPriceAscending = true;
        }
#pragma endregion

    private:
        void UpdateSortButtonText() {
            // Если хочешь, можешь менять текст сортировочных кнопок,
            // сейчас они короткие (№/Баз/Итг) — можно оставить так.
        }

        void RefreshGrid() {
            this->dataGridView->Rows->Clear();
            const std::vector<Room*> rooms = hotel->getRooms();

            for (size_t i = 0; i < rooms.size(); ++i) {
                Room* room = rooms[i];
                array<String^>^ row = gcnew array<String^>(5);
                row[0] = room->getRoomNumber().ToString();
                row[1] = gcnew String(room->getRoomType().c_str());
                row[2] = room->getBasePrice().ToString("F2");
                row[3] = room->calculatePrice().ToString("F2");
                String^ discountStr = room->hasNoDiscount()
                    ? L"Нет"
                    : (room->getDiscountPercentage().ToString("F1") + L"%");
                row[4] = discountStr;

                int rowIndex = this->dataGridView->Rows->Add(row);
                this->dataGridView->Rows[rowIndex]->Tag = System::IntPtr(room);
            }
            UpdateAverageLabel();
        }

        void UpdateAverageLabel() {
            try {
                double avg = hotel->calculateAveragePrice();
                this->labelAverage->Text = String::Format(L"Средняя цена: {0:F2}", avg);
            }
            catch (const std::exception&) {
                this->labelAverage->Text = L"Средняя цена: ---";
            }
        }

    private: System::Void buttonAddClick(System::Object^ sender, System::EventArgs^ e) {
        RoomForm^ form = gcnew RoomForm(hotel);
        if (form->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
            RefreshGrid();
        }
    }

    private: System::Void buttonDeleteClick(System::Object^ sender, System::EventArgs^ e) {
        if (this->dataGridView->SelectedRows->Count == 0) {
            MessageBox::Show(L"Выберите комнату для удаления!", L"Ошибка",
                MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (MessageBox::Show(L"Удалить выбранную комнату?", L"Подтверждение",
            MessageBoxButtons::YesNo, MessageBoxIcon::Question) !=
            System::Windows::Forms::DialogResult::Yes) {
            return;
        }

        DataGridViewRow^ selectedRow = this->dataGridView->SelectedRows[0];
        System::IntPtr ptr = safe_cast<System::IntPtr>(selectedRow->Tag);
        Room* room = static_cast<Room*>(ptr.ToPointer());

        const std::vector<Room*> rooms = hotel->getRooms();
        int index = -1;
        for (int i = 0; i < (int)rooms.size(); ++i) {
            if (rooms[i] == room) { index = i; break; }
        }

        if (index == -1) {
            MessageBox::Show(L"Комната не найдена!", L"Ошибка",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        //db->deleteRoom(room->getRoomNumber());
        hotel->removeRoomAt(index);
        RefreshGrid();
    }

    private: System::Void buttonLoadClick(System::Object^ sender, System::EventArgs^ e) {
        OpenFileDialog^ dialog = gcnew OpenFileDialog();
        dialog->Filter = L"CSV файлы (*.csv)|*.csv|All files (*.*)|*.*";
        dialog->Title = L"Загрузить CSV";

        if (dialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
            return;

        try {
            String^ fileName = dialog->FileName;
            std::string filePath = msclr::interop::marshal_as<std::string>(fileName);
            hotel->clearRooms();
            db->clearAllRooms();

            std::ifstream file(filePath);
            if (!file.is_open()) {
                MessageBox::Show(L"Не удалось открыть файл!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            std::string line;
            while (std::getline(file, line)) {
                if (line.empty()) continue;

                std::stringstream ss(line);
                std::string token;
                std::vector<std::string> tokens;
                while (std::getline(ss, token, ',')) {
                    tokens.push_back(token);
                }
                if (tokens.size() != 5) continue;

                try {
                    int roomNumber = std::stoi(tokens[0]);
                    std::string roomType = tokens[1];
                    double basePrice = std::stod(tokens[2]);
                    std::string discountType = tokens[3];
                    double discountPercent = 0.0;
                    if (!tokens[4].empty())
                        discountPercent = std::stod(tokens[4]);

                    std::unique_ptr<PricingStrategy> strategy;
                    if (discountType == "NoDiscount") {
                        strategy = std::make_unique<NoDiscount>();
                    }
                    else {
                        strategy = std::make_unique<PercentageDiscount>(discountPercent);
                    }

                    Room* room = nullptr;
                    if (roomType == "Standard") {
                        room = new StandardRoom(roomNumber, basePrice, std::move(strategy));
                    }
                    else if (roomType == "Luxury") {
                        room = new LuxuryRoom(roomNumber, basePrice, std::move(strategy));
                    }

                    if (room) {
                        hotel->addRoom(room);
                        db->insertRoom(room);
                    }
                }
                catch (const std::exception&) {
                    continue;
                }
            }
            file.close();
            RefreshGrid();
            MessageBox::Show(L"CSV загружен и сохранён в БД!", L"Успех",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        catch (const std::exception& ex) {
            String^ errorMsg = gcnew String(ex.what());
            MessageBox::Show(errorMsg, L"Ошибка",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    private: System::Void buttonSaveClick(System::Object^ sender, System::EventArgs^ e) {
        SaveFileDialog^ dialog = gcnew SaveFileDialog();
        dialog->Filter = L"CSV файлы (*.csv)|*.csv";
        dialog->Title = L"Сохранить CSV";
        dialog->DefaultExt = L"csv";

        if (dialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
            return;

        try {
            String^ fileName = dialog->FileName;
            std::string filePath = msclr::interop::marshal_as<std::string>(fileName);
            std::ofstream file(filePath);

            if (!file.is_open()) {
                MessageBox::Show(L"Не удалось создать файл!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            const std::vector<Room*> rooms = hotel->getRooms();
            for (const auto room : rooms) {
                file << room->getRoomNumber() << ",";
                file << room->getRoomType() << ",";
                file << std::fixed << std::setprecision(2)
                    << room->getBasePrice() << ",";

                if (room->hasNoDiscount()) {
                    file << "NoDiscount,";
                    file << std::fixed << std::setprecision(2) << 0.0 << "\n";
                }
                else {
                    file << "Percentage,";
                    file << std::fixed << std::setprecision(2)
                        << room->getDiscountPercentage() << "\n";
                }
            }
            file.close();
            MessageBox::Show(L"CSV сохранён!", L"Успех",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        catch (const std::exception& ex) {
            String^ errorMsg = gcnew String(ex.what());
            MessageBox::Show(errorMsg, L"Ошибка",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

   private: System::Void buttonSaveSqlClick(System::Object^ sender, System::EventArgs^ e)
   {
       if (db->saveAllRooms(*hotel))
           MessageBox::Show(L"Данные сохранены в hotel.db", L"SQL",
               MessageBoxButtons::OK, MessageBoxIcon::Information);
       else
           MessageBox::Show(L"Ошибка сохранения в hotel.db", L"SQL",
               MessageBoxButtons::OK, MessageBoxIcon::Error);
   }

    private: System::Void buttonLoadSqlClick(System::Object^ sender, System::EventArgs^ e)
    {
        db->loadRooms(*hotel);
        RefreshGrid();
        MessageBox::Show(L"Данные загружены из hotel.db", L"SQL",
            MessageBoxButtons::OK, MessageBoxIcon::Information);
    }




    private: System::Void buttonSortNumberClick(System::Object^ sender, System::EventArgs^ e) {
        hotel->sortByRoomNumber(sortNumberAscending);
        sortNumberAscending = !sortNumberAscending;
        RefreshGrid();
    }

    private: System::Void buttonSortBasePriceClick(System::Object^ sender, System::EventArgs^ e) {
        hotel->sortByBasePrice(sortBasePriceAscending);
        sortBasePriceAscending = !sortBasePriceAscending;
        RefreshGrid();
    }

    private: System::Void buttonSortFinalPriceClick(System::Object^ sender, System::EventArgs^ e) {
        hotel->sortByFinalPrice(sortFinalPriceAscending);
        sortFinalPriceAscending = !sortFinalPriceAscending;
        RefreshGrid();
    }

    };
}
