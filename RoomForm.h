#pragma once
#include <msclr/marshal_cppstd.h>
#include <vector>
#include <memory>
#include "Hotel.h"
#include "Room.h"
#include "HotelDb.h"

namespace HotelSystem {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class RoomForm : public Form {
    private:
        Hotel* hotel;
        HotelDb* db;           // ← НОВОЕ: БД
        Room* editingRoom;
        bool isEditMode;
        bool suppressEvents;

        Label^ labelMode;
        ComboBox^ comboMode;
        Label^ labelSelectRoom;
        ComboBox^ comboSelectRoom;
        Label^ labelRoomNumber;
        TextBox^ textRoomNumber;
        Label^ labelRoomType;
        ComboBox^ comboRoomType;
        Label^ labelBasePrice;
        TextBox^ textBasePrice;
        Label^ labelDiscountType;
        ComboBox^ comboDiscountType;
        Label^ labelDiscountPercent;
        TextBox^ textDiscountPercent;
        Button^ buttonOK;
        Button^ buttonCancel;

    public:
        RoomForm(Hotel* h) : hotel(h), db(new HotelDb("hotel.db")), editingRoom(nullptr),
            isEditMode(false), suppressEvents(false) {
            InitializeComponent();

            suppressEvents = true;
            comboMode->SelectedIndex = 0;
            suppressEvents = false;

            SetEditUI(false);
        }

        ~RoomForm() {
            if (components) {
                delete components;
            }
            delete db;
        }

    private:
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void) {
            this->labelMode = gcnew Label();
            this->comboMode = gcnew ComboBox();
            this->labelSelectRoom = gcnew Label();
            this->comboSelectRoom = gcnew ComboBox();
            this->labelRoomNumber = gcnew Label();
            this->textRoomNumber = gcnew TextBox();
            this->labelRoomType = gcnew Label();
            this->comboRoomType = gcnew ComboBox();
            this->labelBasePrice = gcnew Label();
            this->textBasePrice = gcnew TextBox();
            this->labelDiscountType = gcnew Label();
            this->comboDiscountType = gcnew ComboBox();
            this->labelDiscountPercent = gcnew Label();
            this->textDiscountPercent = gcnew TextBox();
            this->buttonOK = gcnew Button();
            this->buttonCancel = gcnew Button();
            this->SuspendLayout();

            // Mode
            this->labelMode->AutoSize = true;
            this->labelMode->Location = System::Drawing::Point(15, 15);
            this->labelMode->Text = L"Режим:";
            this->comboMode->Location = System::Drawing::Point(150, 12);
            this->comboMode->Size = System::Drawing::Size(150, 21);
            this->comboMode->DropDownStyle = ComboBoxStyle::DropDownList;
            this->comboMode->Items->Add(L"Добавить");
            this->comboMode->Items->Add(L"Редактировать");
            this->comboMode->SelectedIndex = 0;
            this->comboMode->SelectedIndexChanged += gcnew EventHandler(this, &RoomForm::comboModeSelectedIndexChanged);

            // Select room
            this->labelSelectRoom->AutoSize = true;
            this->labelSelectRoom->Location = System::Drawing::Point(15, 45);
            this->labelSelectRoom->Text = L"Выберите комнату:";
            this->comboSelectRoom->Location = System::Drawing::Point(150, 42);
            this->comboSelectRoom->Size = System::Drawing::Size(150, 21);
            this->comboSelectRoom->DropDownStyle = ComboBoxStyle::DropDownList;
            this->comboSelectRoom->SelectedIndexChanged += gcnew EventHandler(this, &RoomForm::comboSelectRoomSelectedIndexChanged);

            // Room number
            this->labelRoomNumber->AutoSize = true;
            this->labelRoomNumber->Location = System::Drawing::Point(15, 80);
            this->labelRoomNumber->Text = L"Номер комнаты:";
            this->textRoomNumber->Location = System::Drawing::Point(150, 77);
            this->textRoomNumber->Size = System::Drawing::Size(150, 20);

            // Room type
            this->labelRoomType->AutoSize = true;
            this->labelRoomType->Location = System::Drawing::Point(15, 110);
            this->labelRoomType->Text = L"Тип комнаты:";
            this->comboRoomType->Location = System::Drawing::Point(150, 107);
            this->comboRoomType->Size = System::Drawing::Size(150, 21);
            this->comboRoomType->Items->Add(L"Standard");
            this->comboRoomType->Items->Add(L"Luxury");
            this->comboRoomType->DropDownStyle = ComboBoxStyle::DropDownList;
            this->comboRoomType->SelectedIndex = 0;

            // Base price
            this->labelBasePrice->AutoSize = true;
            this->labelBasePrice->Location = System::Drawing::Point(15, 140);
            this->labelBasePrice->Text = L"Базовая цена:";
            this->textBasePrice->Location = System::Drawing::Point(150, 137);
            this->textBasePrice->Size = System::Drawing::Size(150, 20);

            // Discount type
            this->labelDiscountType->AutoSize = true;
            this->labelDiscountType->Location = System::Drawing::Point(15, 170);
            this->labelDiscountType->Text = L"Тип скидки:";
            this->comboDiscountType->Location = System::Drawing::Point(150, 167);
            this->comboDiscountType->Size = System::Drawing::Size(150, 21);
            this->comboDiscountType->Items->Add(L"Нет скидки");
            this->comboDiscountType->Items->Add(L"Процентная");
            this->comboDiscountType->DropDownStyle = ComboBoxStyle::DropDownList;
            this->comboDiscountType->SelectedIndex = 0;
            this->comboDiscountType->SelectedIndexChanged += gcnew EventHandler(this, &RoomForm::comboDiscountTypeSelectedIndexChanged);

            // Discount percent
            this->labelDiscountPercent->AutoSize = true;
            this->labelDiscountPercent->Location = System::Drawing::Point(15, 200);
            this->labelDiscountPercent->Text = L"Процент скидки (%):";
            this->textDiscountPercent->Location = System::Drawing::Point(150, 197);
            this->textDiscountPercent->Size = System::Drawing::Size(150, 20);
            this->textDiscountPercent->Enabled = false;

            // Buttons
            this->buttonOK->Location = System::Drawing::Point(150, 235);
            this->buttonOK->Size = System::Drawing::Size(70, 30);
            this->buttonOK->Text = L"Добавить";
            this->buttonOK->Click += gcnew EventHandler(this, &RoomForm::buttonOKClick);

            this->buttonCancel->Location = System::Drawing::Point(230, 235);
            this->buttonCancel->Size = System::Drawing::Size(70, 30);
            this->buttonCancel->Text = L"Отмена";
            this->buttonCancel->Click += gcnew EventHandler(this, &RoomForm::buttonCancelClick);

            // Form
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(320, 285);
            this->Controls->Add(this->labelMode);
            this->Controls->Add(this->comboMode);
            this->Controls->Add(this->labelSelectRoom);
            this->Controls->Add(this->comboSelectRoom);
            this->Controls->Add(this->labelRoomNumber);
            this->Controls->Add(this->textRoomNumber);
            this->Controls->Add(this->labelRoomType);
            this->Controls->Add(this->comboRoomType);
            this->Controls->Add(this->labelBasePrice);
            this->Controls->Add(this->textBasePrice);
            this->Controls->Add(this->labelDiscountType);
            this->Controls->Add(this->comboDiscountType);
            this->Controls->Add(this->labelDiscountPercent);
            this->Controls->Add(this->textDiscountPercent);
            this->Controls->Add(this->buttonOK);
            this->Controls->Add(this->buttonCancel);
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;
            this->Text = L"Добавить комнату";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

    private: void LoadRoomsToCombo() {
        suppressEvents = true;
        this->comboSelectRoom->Items->Clear();

        const std::vector<Room*> rooms = hotel->getRooms();
        for (Room* r : rooms) {
            this->comboSelectRoom->Items->Add(r->getRoomNumber().ToString());
        }

        if (this->comboSelectRoom->Items->Count > 0) {
            this->comboSelectRoom->SelectedIndex = 0;
        }
        suppressEvents = false;
    }

    private: Room* FindRoomByNumber(int roomNumber) {
        const std::vector<Room*> rooms = hotel->getRooms();
        for (Room* r : rooms) {
            if (r->getRoomNumber() == roomNumber) {
                return r;
            }
        }
        return nullptr;
    }

    private: void FillFieldsFromRoom(Room* room) {
        if (!room) return;

        suppressEvents = true;
        editingRoom = room;

        this->textRoomNumber->Text = room->getRoomNumber().ToString();
        this->textBasePrice->Text = room->getBasePrice().ToString("F2");

        StandardRoom* stdRoom = dynamic_cast<StandardRoom*>(room);
        this->comboRoomType->SelectedIndex = (stdRoom != nullptr) ? 0 : 1;

        if (room->hasNoDiscount()) {
            this->comboDiscountType->SelectedIndex = 0;
            this->textDiscountPercent->Enabled = false;
            this->textDiscountPercent->Clear();
        }
        else {
            this->comboDiscountType->SelectedIndex = 1;
            this->textDiscountPercent->Enabled = true;
            this->textDiscountPercent->Text = room->getDiscountPercentage().ToString("F2");
        }

        suppressEvents = false;
    }

    private: void SetEditUI(bool edit) {
        isEditMode = edit;
        this->labelSelectRoom->Visible = edit;
        this->comboSelectRoom->Visible = edit;
        this->Text = edit ? L"Редактировать комнату" : L"Добавить комнату";
        this->buttonOK->Text = edit ? L"Сохранить" : L"Добавить";
        this->textRoomNumber->ReadOnly = edit;
    }

    private: String^ ValidateFields() {
        if (String::IsNullOrWhiteSpace(this->textRoomNumber->Text)) {
            return L"Введите номер комнаты!";
        }

        int roomNum;
        if (!Int32::TryParse(this->textRoomNumber->Text, roomNum)) {
            return L"Неверный формат номера комнаты!";
        }
        if (roomNum < 1 || roomNum > 9999) {
            return L"Номер комнаты должен быть от 1 до 9999!";
        }

        if (String::IsNullOrWhiteSpace(this->textBasePrice->Text)) {
            return L"Введите базовую цену!";
        }

        double basePrice;
        if (!Double::TryParse(this->textBasePrice->Text, basePrice)) {
            return L"Неверный формат базовой цены!";
        }
        if (basePrice <= 0) {
            return L"Базовая цена должна быть больше 0!";
        }

        int roomType = this->comboRoomType->SelectedIndex;
        double minPrice = (roomType == 0) ? 100.0 : 5000.0;
        double maxPrice = (roomType == 0) ? 5000.0 : 15000.0;
        if (basePrice < minPrice || basePrice > maxPrice) {
            return String::Format(L"Цена для {0} должна быть от {1} до {2}!",
                (roomType == 0) ? L"Standard" : L"Luxury", minPrice, maxPrice);
        }

        if (this->comboDiscountType->SelectedIndex == 1) {
            if (String::IsNullOrWhiteSpace(this->textDiscountPercent->Text)) {
                return L"Введите процент скидки!";
            }

            double discountPercent;
            if (!Double::TryParse(this->textDiscountPercent->Text, discountPercent)) {
                return L"Неверный формат процента скидки!";
            }
            if (discountPercent < 1) {
                return L"Процент скидки должен быть больше 0!";
            }

            double maxDiscount = (roomType == 0) ? 100.0 : 50.0;
            if (discountPercent > maxDiscount) {
                return String::Format(L"Максимальная скидка для {0}: {1}%!",
                    (roomType == 0) ? L"Standard" : L"Luxury", maxDiscount);
            }
        }

        if (this->comboRoomType->SelectedIndex == -1) {
            return L"Выберите тип комнаты!";
        }
        if (this->comboDiscountType->SelectedIndex == -1) {
            return L"Выберите тип скидки!";
        }

        return nullptr;
    }

    private: System::Void comboModeSelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
        if (suppressEvents) return;

        bool edit = (this->comboMode->SelectedIndex == 1);
        SetEditUI(edit);

        if (edit) {
            LoadRoomsToCombo();
            bool hasRooms = (this->comboSelectRoom->Items->Count > 0);
            this->buttonOK->Enabled = hasRooms;

            if (!hasRooms) {
                MessageBox::Show(L"Нет комнат для редактирования!", L"Информация",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            else {
                this->buttonOK->Enabled = true;
                editingRoom = nullptr;
                this->textRoomNumber->Clear();
                this->textBasePrice->Clear();
                this->comboRoomType->SelectedIndex = 0;
                this->comboDiscountType->SelectedIndex = 0;
                this->textDiscountPercent->Enabled = false;
                this->textDiscountPercent->Clear();
            }
        }
    }

    private: System::Void comboSelectRoomSelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
        if (suppressEvents) return;
        if (this->comboSelectRoom->SelectedIndex == -1) return;

        int num = Int32::Parse(this->comboSelectRoom->SelectedItem->ToString());
        Room* r = FindRoomByNumber(num);
        FillFieldsFromRoom(r);
    }

    private: System::Void comboDiscountTypeSelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
        if (this->comboDiscountType->SelectedIndex == 0) {
            this->textDiscountPercent->Enabled = false;
            this->textDiscountPercent->Clear();
        }
        else {
            this->textDiscountPercent->Enabled = true;
        }
    }

    private: System::Void buttonOKClick(System::Object^ sender, System::EventArgs^ e) {
        String^ errorMsg = ValidateFields();
        if (!String::IsNullOrEmpty(errorMsg)) {
            MessageBox::Show(errorMsg, L"Ошибка валидации!",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        int roomNumber = Int32::Parse(this->textRoomNumber->Text);
        double basePrice = Double::Parse(this->textBasePrice->Text);
        int roomType = this->comboRoomType->SelectedIndex;  // 0=Standard, 1=Luxury
        int discountType = this->comboDiscountType->SelectedIndex;  // 0=NoDiscount, 1=Percentage

        // ← НОВОЕ: Проверка уникальности номера при добавлении
        if (!isEditMode && hotel->isRoomNumberExists(roomNumber)) {
            MessageBox::Show(L"Комната с таким номером уже существует!", L"Ошибка",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        std::unique_ptr<PricingStrategy> strategy;
        if (discountType == 0) {
            strategy = std::make_unique<NoDiscount>();
        }
        else {
            double discountPercent = Double::Parse(this->textDiscountPercent->Text);
            strategy = std::make_unique<PercentageDiscount>(discountPercent);
        }

        Room* newRoom = nullptr;
        if (roomType == 0) {
            newRoom = new StandardRoom(roomNumber, basePrice, std::move(strategy));
        }
        else {
            newRoom = new LuxuryRoom(roomNumber, basePrice, std::move(strategy));
        }

        if (!isEditMode) {
            // ДОБАВЛЕНИЕ
            hotel->addRoom(newRoom);
            //db->insertRoom(newRoom);  // ← НОВОЕ: Сохранение в БД
        }
        else {
            // РЕДАКТИРОВАНИЕ
            if (this->comboSelectRoom->SelectedIndex == -1) {
                MessageBox::Show(L"Выберите комнату для редактирования!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                delete newRoom;
                return;
            }

            int hotelIndex = -1;
            const std::vector<Room*> rooms = hotel->getRooms();
            for (int i = 0; i < (int)rooms.size(); i++) {
                if (rooms[i]->getRoomNumber() == roomNumber) {
                    hotelIndex = i;
                    break;
                }
            }

            if (hotelIndex == -1) {
                MessageBox::Show(L"Комната не найдена в отеле!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                delete newRoom;
                return;
            }

            hotel->removeRoomAt(hotelIndex);
            hotel->addRoom(newRoom);
            //db->updateRoom(newRoom);  // ← НОВОЕ: Обновление в БД
        }

        this->DialogResult = System::Windows::Forms::DialogResult::OK;
        this->Close();
    }

    private: System::Void buttonCancelClick(System::Object^ sender, System::EventArgs^ e) {
        this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        this->Close();
    }
    };
}
