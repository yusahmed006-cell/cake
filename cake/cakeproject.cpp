
#include <iostream>
#include <fstream>
#include <string>

#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

using namespace System;
using namespace System::IO;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

// CAKE CLASS
public ref class Cake
{
public:
    int id;
    String^ name;
    String^ cakeType;
    String^ flavor;
    float weight;
    String^ toppings;
    float price;
};

// CAKE FORM
public ref class CakeForm : public Form
{
private:

    TextBox^ txtName;
    ComboBox^ cmbType;
    ComboBox^ cmbFlavor;
    ComboBox^ cmbWeight;
    ComboBox^ cmbToppings;

    Label^ lblPrice;
    Label^ lblID;

    TextBox^ txtSearch;
    DataGridView^ grid;

    List<Cake^>^ orders;

    int orderCount;

    Color burgundy;
    Color pink;
    Color cream;
    Color darkText;

    Panel^ scrollPanel;

public:

    // LABEL FUNCTION
    void AddLabel(Panel^ panel, String^ text, int x, int y)
    {
        Label^ lbl = gcnew Label();

        lbl->Text = text;
        lbl->Location = Point(x, y);
        lbl->Size = Drawing::Size(380, 25);
        lbl->ForeColor = darkText;
        lbl->Font = gcnew Drawing::Font(
            "Segoe UI", 10, FontStyle::Bold);

        panel->Controls->Add(lbl);
    }

    // TEXTBOX FUNCTION
    TextBox^ AddTextBox(
        Panel^ panel, int x, int y, int width)
    {
        TextBox^ txt = gcnew TextBox();

        txt->Location = Point(x, y);
        txt->Size = Drawing::Size(width, 30);
        txt->Font = gcnew Drawing::Font("Segoe UI", 10);

        panel->Controls->Add(txt);

        return txt;
    }

    // COMBOBOX FUNCTION
    ComboBox^ AddCombo(Panel^ panel, int x, int y)
    {
        ComboBox^ cmb = gcnew ComboBox();

        cmb->Location = Point(x, y);
        cmb->Size = Drawing::Size(380, 30);
        cmb->DropDownStyle = ComboBoxStyle::DropDownList;

        panel->Controls->Add(cmb);

        return cmb;
    }

    // BUTTON FUNCTION
    Button^ AddButton(
        Control^ parent,
        String^ text,
        int x,
        int y,
        int width)
    {
        Button^ btn = gcnew Button();

        btn->Text = text;
        btn->Location = Point(x, y);
        btn->Size = Drawing::Size(width, 42);
        btn->BackColor = burgundy;
        btn->ForeColor = Color::White;
        btn->FlatStyle = FlatStyle::Flat;
        btn->FlatAppearance->BorderSize = 0;

        btn->Font = gcnew Drawing::Font(
            "Segoe UI", 9, FontStyle::Bold);

        btn->Cursor = Cursors::Hand;

        parent->Controls->Add(btn);

        return btn;
    }

    // CONSTRUCTOR
    CakeForm()
    {
        orderCount = 0;

        burgundy = Color::FromArgb(107, 53, 71);
        pink = Color::FromArgb(226, 177, 190);
        cream = Color::FromArgb(250, 244, 239);
        darkText = Color::FromArgb(65, 48, 53);

        orders = gcnew List<Cake^>();

        this->Text = "Cake House | Order Management";

        this->Size = Drawing::Size(1100, 760);
        this->MinimumSize = Drawing::Size(900, 600);

        this->StartPosition =
            FormStartPosition::CenterScreen;

        this->WindowState = FormWindowState::Maximized;
        this->BackColor = cream;

        this->Font = gcnew Drawing::Font(
            "Segoe UI", 10);

        // HEADER
        Panel^ header = gcnew Panel();

        header->BackColor = burgundy;
        header->Dock = DockStyle::Top;
        header->Height = 100;

        this->Controls->Add(header);

        // HEADER TITLE
        Label^ title = gcnew Label();

        title->Text = "CAKE HOUSE";
        title->ForeColor = Color::White;

        title->Font = gcnew Drawing::Font(
            "Georgia", 25, FontStyle::Bold);

        title->Location = Point(0, 12);
        title->Size = Drawing::Size(1100, 42);

        title->Anchor = AnchorStyles::Top |
            AnchorStyles::Left |
            AnchorStyles::Right;

        title->TextAlign =
            ContentAlignment::MiddleCenter;

        header->Controls->Add(title);

        // HEADER SUBTITLE
        Label^ subtitle = gcnew Label();

        subtitle->Text =
            "CUSTOM CAKE ORDER MANAGEMENT SYSTEM";

        subtitle->ForeColor =
            Color::FromArgb(245, 220, 228);

        subtitle->Font = gcnew Drawing::Font(
            "Segoe UI", 10, FontStyle::Regular);

        subtitle->Location = Point(0, 57);
        subtitle->Size = Drawing::Size(1100, 25);

        subtitle->Anchor = AnchorStyles::Top |
            AnchorStyles::Left |
            AnchorStyles::Right;

        subtitle->TextAlign =
            ContentAlignment::MiddleCenter;

        header->Controls->Add(subtitle);

        // MAIN SCROLL PANEL
        scrollPanel = gcnew Panel();

        scrollPanel->BackColor = cream;

        scrollPanel->Dock = DockStyle::Fill;

        scrollPanel->AutoScroll = true;

        scrollPanel->AutoScrollMinSize =
            Drawing::Size(1100, 850);

        this->Controls->Add(scrollPanel);

        // KEEP HEADER AT TOP
        header->BringToFront();

        // LEFT ORDER PANEL
        Panel^ orderPanel = gcnew Panel();

        orderPanel->BackColor = Color::White;

        orderPanel->Location = Point(30, 25);

        orderPanel->Size = Drawing::Size(440, 565);

        orderPanel->BorderStyle =
            BorderStyle::FixedSingle;

        scrollPanel->Controls->Add(orderPanel);

        // ORDER HEADING
        Label^ orderHeading = gcnew Label();

        orderHeading->Text = "PLACE YOUR CAKE ORDER";

        orderHeading->Font = gcnew Drawing::Font(
            "Segoe UI", 15, FontStyle::Bold);

        orderHeading->ForeColor = burgundy;

        orderHeading->Location = Point(20, 15);

        orderHeading->Size = Drawing::Size(390, 35);

        orderPanel->Controls->Add(orderHeading);

        // CUSTOMER NAME
        AddLabel(orderPanel, "Customer Name", 25, 70);

        txtName = AddTextBox(
            orderPanel, 25, 95, 380);

        // ORDER ID
        AddLabel(orderPanel, "Order ID", 25, 135);

        lblID = gcnew Label();

        lblID->Text = "Auto Generated";

        lblID->Location = Point(25, 160);

        lblID->Size = Drawing::Size(380, 30);

        lblID->ForeColor = burgundy;

        orderPanel->Controls->Add(lblID);

        // CAKE TYPE
        AddLabel(orderPanel, "Cake Type", 25, 200);

        cmbType = AddCombo(orderPanel, 25, 225);

        cmbType->Items->Add("Birthday Cake");
        cmbType->Items->Add("Wedding Cake");
        cmbType->Items->Add("Heart Cake");
        cmbType->Items->Add("Custom Cake");

        // CAKE FLAVOR
        AddLabel(orderPanel, "Cake Flavor", 25, 265);

        cmbFlavor = AddCombo(orderPanel, 25, 290);

        cmbFlavor->Items->Add("Chocolate");
        cmbFlavor->Items->Add("Vanilla");
        cmbFlavor->Items->Add("Red Velvet");
        cmbFlavor->Items->Add("Strawberry");
        cmbFlavor->Items->Add("Lotus Biscoff");

        // CAKE WEIGHT
        AddLabel(orderPanel, "Cake Weight", 25, 330);

        cmbWeight = AddCombo(orderPanel, 25, 355);

        cmbWeight->Items->Add("1 KG");
        cmbWeight->Items->Add("2 KG");
        cmbWeight->Items->Add("3 KG");
        cmbWeight->Items->Add("4 KG");

        // CAKE TOPPINGS
        AddLabel(orderPanel, "Cake Toppings", 25, 395);

        cmbToppings = AddCombo(orderPanel, 25, 420);

        cmbToppings->Items->Add("Chocolate Chips");
        cmbToppings->Items->Add("Strawberries");
        cmbToppings->Items->Add("Oreo");
        cmbToppings->Items->Add("KitKat");
        cmbToppings->Items->Add("Fresh Fruits");
        cmbToppings->Items->Add("None");

        // PRICE PANEL
        Panel^ pricePanel = gcnew Panel();

        pricePanel->BackColor =
            Color::FromArgb(250, 235, 240);

        pricePanel->Location = Point(25, 465);

        pricePanel->Size = Drawing::Size(380, 65);

        orderPanel->Controls->Add(pricePanel);

        // PRICE TITLE
        Label^ priceTitle = gcnew Label();

        priceTitle->Text = "TOTAL PRICE";

        priceTitle->ForeColor = burgundy;

        priceTitle->Font = gcnew Drawing::Font(
            "Segoe UI", 10, FontStyle::Bold);

        priceTitle->Location = Point(15, 7);

        priceTitle->Size = Drawing::Size(140, 25);

        pricePanel->Controls->Add(priceTitle);

        // PRICE LABEL
        lblPrice = gcnew Label();

        lblPrice->Text = "Rs. 0";

        lblPrice->ForeColor = burgundy;

        lblPrice->Font = gcnew Drawing::Font(
            "Segoe UI", 19, FontStyle::Bold);

        lblPrice->Location = Point(15, 30);

        lblPrice->Size = Drawing::Size(250, 30);

        pricePanel->Controls->Add(lblPrice);

        // AUTOMATIC PRICE UPDATE
        cmbWeight->SelectedIndexChanged +=
            gcnew EventHandler(
                this, &CakeForm::UpdatePrice);

        cmbToppings->SelectedIndexChanged +=
            gcnew EventHandler(
                this, &CakeForm::UpdatePrice);

        // RIGHT ORDER RECORDS PANEL
        Panel^ recordsPanel = gcnew Panel();

        recordsPanel->BackColor = Color::White;

        recordsPanel->Location = Point(490, 25);

        recordsPanel->Size = Drawing::Size(580, 565);

        recordsPanel->BorderStyle =
            BorderStyle::FixedSingle;

        scrollPanel->Controls->Add(recordsPanel);

        // RECORDS HEADING
        Label^ recordsHeading = gcnew Label();

        recordsHeading->Text = "ORDER RECORDS";

        recordsHeading->Font = gcnew Drawing::Font(
            "Segoe UI", 15, FontStyle::Bold);

        recordsHeading->ForeColor = burgundy;

        recordsHeading->Location = Point(20, 15);

        recordsHeading->Size = Drawing::Size(300, 35);

        recordsPanel->Controls->Add(recordsHeading);

        // SEARCH BOX
        txtSearch = gcnew TextBox();

        txtSearch->Location = Point(20, 65);

        txtSearch->Size = Drawing::Size(340, 32);

        txtSearch->Font = gcnew Drawing::Font(
            "Segoe UI", 10);

        txtSearch->ForeColor = darkText;

        txtSearch->Text = "Enter Order ID";

        recordsPanel->Controls->Add(txtSearch);

        // SEARCH BUTTON
        Button^ searchButton =
            AddButton(
                recordsPanel,
                "SEARCH",
                375,
                62,
                170);

        searchButton->Click +=
            gcnew EventHandler(
                this, &CakeForm::SearchOrder);

        // DATA GRID
        grid = gcnew DataGridView();

        grid->Location = Point(15, 115);

        grid->Size = Drawing::Size(545, 420);

        grid->BackgroundColor = Color::White;

        grid->BorderStyle = BorderStyle::None;

        grid->AllowUserToAddRows = false;

        grid->ReadOnly = true;

        grid->RowHeadersVisible = false;

        grid->AutoSizeColumnsMode =
            DataGridViewAutoSizeColumnsMode::Fill;

        grid->ColumnHeadersDefaultCellStyle->BackColor =
            burgundy;

        grid->ColumnHeadersDefaultCellStyle->ForeColor =
            Color::White;

        grid->ColumnHeadersDefaultCellStyle->Font =
            gcnew Drawing::Font(
                "Segoe UI", 9, FontStyle::Bold);

        grid->EnableHeadersVisualStyles = false;

        grid->DefaultCellStyle->Font =
            gcnew Drawing::Font("Segoe UI", 8);

        // GRID COLUMNS
        grid->Columns->Add("ID", "ID");
        grid->Columns->Add("Name", "Customer");
        grid->Columns->Add("Type", "Cake Type");
        grid->Columns->Add("Flavor", "Flavor");
        grid->Columns->Add("Weight", "Weight");
        grid->Columns->Add("Toppings", "Toppings");
        grid->Columns->Add("Price", "Price");

        recordsPanel->Controls->Add(grid);

        // BOTTOM BUTTONS

        // PLACE ORDER
        Button^ placeButton =
            AddButton(
                scrollPanel,
                "PLACE ORDER",
                90,
                615,
                170);

        placeButton->Click +=
            gcnew EventHandler(
                this, &CakeForm::PlaceOrder);

        // DISPLAY ORDERS
        Button^ displayButton =
            AddButton(
                scrollPanel,
                "DISPLAY ORDERS",
                320,
                615,
                190);

        displayButton->Click +=
            gcnew EventHandler(
                this, &CakeForm::DisplayOrders);

        // CLEAR FORM
        Button^ clearButton =
            AddButton(
                scrollPanel,
                "CLEAR FORM",
                570,
                615,
                170);

        clearButton->Click +=
            gcnew EventHandler(
                this, &CakeForm::ClearForm);

        // EXIT
        Button^ exitButton =
            AddButton(
                scrollPanel,
                "EXIT",
                800,
                615,
                170);

        exitButton->Click +=
            gcnew EventHandler(
                this, &CakeForm::ExitApp);

        // FINAL SCROLL CONFIGURATION
        scrollPanel->AutoScroll = true;

        scrollPanel->AutoScrollMinSize =
            Drawing::Size(1100, 850);

        scrollPanel->PerformLayout();
    }

    // PRICE CALCULATION
    float CalculatePrice()
    {
        if (cmbWeight->SelectedIndex == -1)
            return 0;

        float price =
            (cmbWeight->SelectedIndex + 1) * 1000;

        if (cmbToppings->SelectedIndex != -1 &&
            cmbToppings->SelectedIndex != 5)
        {
            price += 300;
        }

        return price;
    }

    // UPDATE PRICE
    void UpdatePrice(Object^ sender, EventArgs^ e)
    {
        if (cmbWeight->SelectedIndex != -1 &&
            cmbToppings->SelectedIndex != -1)
        {
            lblPrice->Text =
                "Rs. " +
                CalculatePrice().ToString("0.00");
        }
        else
        {
            lblPrice->Text = "Rs. 0";
        }
    }

    // PLACE ORDER
    void PlaceOrder(Object^ sender, EventArgs^ e)
    {
        if (String::IsNullOrWhiteSpace(txtName->Text) ||
            cmbType->SelectedIndex == -1 ||
            cmbFlavor->SelectedIndex == -1 ||
            cmbWeight->SelectedIndex == -1 ||
            cmbToppings->SelectedIndex == -1)
        {
            MessageBox::Show(
                "Please fill all order details!",
                "Missing Information");

            return;
        }

        Cake^ c = gcnew Cake();

        c->id = ++orderCount;

        c->name = txtName->Text;

        c->cakeType = cmbType->Text;

        c->flavor = cmbFlavor->Text;

        c->weight =
            (float)(cmbWeight->SelectedIndex + 1);

        c->toppings = cmbToppings->Text;

        c->price = CalculatePrice();

        orders->Add(c);

        lblID->Text = c->id.ToString();

        SaveToExcel(c);

        RefreshTable();

        MessageBox::Show(
            "Cake Order Placed Successfully!\n\nTotal Price: Rs. " +
            c->price.ToString("0.00"),
            "Order Confirmation");

        ClearForm(sender, e);
    }

    // SAVE ORDER IN CSV FILE
    void SaveToExcel(Cake^ c)
    {
        String^ path = "CakeOrders.csv";

        try
        {
            bool newFile = true;

            if (File::Exists(path))
            {
                FileInfo^ info =
                    gcnew FileInfo(path);

                newFile = (info->Length == 0);
            }

            StreamWriter^ file =
                gcnew StreamWriter(path, true);

            if (newFile)
            {
                file->WriteLine(
                    "Order ID,Customer Name,Cake Type,Flavor,Weight,Toppings,Price");
            }

            file->WriteLine(
                c->id.ToString() + "," +
                Csv(c->name) + "," +
                Csv(c->cakeType) + "," +
                Csv(c->flavor) + "," +
                c->weight.ToString() + "," +
                Csv(c->toppings) + "," +
                c->price.ToString("0.00"));

            file->Close();
        }
        catch (Exception^)
        {
            MessageBox::Show(
                "Unable to save order in CSV file!");
        }
    }

    // CSV FORMATTING
    String^ Csv(String^ value)
    {
        return "\"" +
            value->Replace("\"", "\"\"") +
            "\"";
    }

    // DISPLAY ALL ORDERS
    void DisplayOrders(Object^ sender, EventArgs^ e)
    {
        RefreshTable();

        if (orders->Count == 0)
        {
            MessageBox::Show(
                "No Cake Orders Available!");
        }
    }

    // REFRESH ORDER TABLE
    void RefreshTable()
    {
        grid->Rows->Clear();

        for each(Cake ^ c in orders)
        {
            grid->Rows->Add(
                c->id,
                c->name,
                c->cakeType,
                c->flavor,
                c->weight.ToString() + " KG",
                c->toppings,
                "Rs. " + c->price.ToString("0.00")
            );
        }
    }

    // SEARCH ORDER
    void SearchOrder(Object^ sender, EventArgs^ e)
    {
        int id;

        if (!Int32::TryParse(txtSearch->Text, id))
        {
            MessageBox::Show(
                "Please enter a valid Order ID!");

            return;
        }

        for each(Cake ^ c in orders)
        {
            if (c->id == id)
            {
                MessageBox::Show(
                    "Order ID: " + c->id +
                    "\nCustomer Name: " + c->name +
                    "\nCake Type: " + c->cakeType +
                    "\nFlavor: " + c->flavor +
                    "\nWeight: " + c->weight + " KG" +
                    "\nToppings: " + c->toppings +
                    "\nTotal Price: Rs. " + c->price,
                    "Order Found");

                return;
            }
        }

        MessageBox::Show("Order ID Not Found!");
    }

    // CLEAR FORM
    void ClearForm(Object^ sender, EventArgs^ e)
    {
        txtName->Clear();

        cmbType->SelectedIndex = -1;

        cmbFlavor->SelectedIndex = -1;

        cmbWeight->SelectedIndex = -1;

        cmbToppings->SelectedIndex = -1;

        txtSearch->Clear();

        lblID->Text = "Auto Generated";

        lblPrice->Text = "Rs. 0";
    }

    // EXIT APPLICATION
    void ExitApp(Object^ sender, EventArgs^ e)
    {
        this->Close();
    }
};

// MAIN FUNCTION
[STAThreadAttribute]
int main()
{
    Application::EnableVisualStyles();

    Application::SetCompatibleTextRenderingDefault(false);

    Application::Run(gcnew CakeForm());

    return 0;
}
