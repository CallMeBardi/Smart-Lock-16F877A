
char keypadPort at PORTD;

// LCD
sbit LCD_RS at RB4_bit;
sbit LCD_EN at RB5_bit;
sbit LCD_D4 at RB0_bit;
sbit LCD_D5 at RB1_bit;
sbit LCD_D6 at RB2_bit;
sbit LCD_D7 at RB3_bit;

sbit LCD_RS_Direction at TRISB4_bit;
sbit LCD_EN_Direction at TRISB5_bit;
sbit LCD_D4_Direction at TRISB0_bit;
sbit LCD_D5_Direction at TRISB1_bit;
sbit LCD_D6_Direction at TRISB2_bit;
sbit LCD_D7_Direction at TRISB3_bit;


// Main variables
char entered[4];
char newPassword[4];

unsigned short kp;
unsigned short count;
unsigned short wrongAttempts;
unsigned short changeMode;

char key;


// Read EEPROM
unsigned short ReadEEPROM(unsigned short address) {

    while(EECON1 & 0x02);

    EEADR = address;
    EECON1 = 0x01;

    return EEDATA;
}


// Write EEPROM
void WriteEEPROM(unsigned short address, unsigned short value) {

    while(EECON1 & 0x02);

    EEADR = address;
    EEDATA = value;

    EECON1 = 0x04;

    GIE_bit = 0;

    EECON2 = 0x55;
    EECON2 = 0xAA;

    EECON1 = 0x06;

    GIE_bit = 1;

    while(EECON1 & 0x02);

    EECON1 = 0x00;
}


// Load password from EEPROM
void LoadPassword() {

    if(ReadEEPROM(4) != 0xA5) {

        WriteEEPROM(0, '9');
        WriteEEPROM(1, '0');
        WriteEEPROM(2, '8');
        WriteEEPROM(3, '6');

        WriteEEPROM(4, 0xA5);
    }
}


// Check for menu code 1234
unsigned short IsMenuCode() {

    return (entered[0] == '1' &&
            entered[1] == '2' &&
            entered[2] == '3' &&
            entered[3] == '4');
}


// Check for master password 9086
unsigned short IsMasterPassword() {

    return (entered[0] == '9' &&
            entered[1] == '0' &&
            entered[2] == '8' &&
            entered[3] == '6');
}


// Check stored password
unsigned short IsStoredPassword() {

    return (entered[0] == ReadEEPROM(0) &&
            entered[1] == ReadEEPROM(1) &&
            entered[2] == ReadEEPROM(2) &&
            entered[3] == ReadEEPROM(3));
}


// Compare new password
unsigned short IsNewPassword() {

    return (entered[0] == newPassword[0] &&
            entered[1] == newPassword[1] &&
            entered[2] == newPassword[2] &&
            entered[3] == newPassword[3]);
}


// Display text without storing multiple strings in RAM
void PrintLine(unsigned short row, unsigned short msg) {

    if(row == 1)
        Lcd_Cmd(0x80);
    else
        Lcd_Cmd(0xC0);

    switch(msg) {

        case 1:
            Lcd_Chr_Cp('P'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('s');
            Lcd_Chr_Cp('w'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('r'); Lcd_Chr_Cp('d');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('S'); Lcd_Chr_Cp('y');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('t');
            Lcd_Chr_Cp('e'); Lcd_Chr_Cp('m');
            break;


        case 3:
            Lcd_Chr_Cp('E'); Lcd_Chr_Cp('n');
            Lcd_Chr_Cp('t'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('r'); Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('P'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('s');
            Lcd_Chr_Cp('w'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('r'); Lcd_Chr_Cp('d');
            Lcd_Chr_Cp(':');
            break;

        case 4:
            Lcd_Chr_Cp('1'); Lcd_Chr_Cp(':');
            Lcd_Chr_Cp('C'); Lcd_Chr_Cp('h');
            Lcd_Chr_Cp('a'); Lcd_Chr_Cp('n');
            Lcd_Chr_Cp('g'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('P'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('s');
            break;

        case 5:
            Lcd_Chr_Cp('2'); Lcd_Chr_Cp(':');
            Lcd_Chr_Cp('E'); Lcd_Chr_Cp('x');
            Lcd_Chr_Cp('i'); Lcd_Chr_Cp('t');
            break;

        case 6:
            Lcd_Chr_Cp('O'); Lcd_Chr_Cp('l');
            Lcd_Chr_Cp('d'); Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('P'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('s');
            Lcd_Chr_Cp('w'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('r'); Lcd_Chr_Cp('d');
            Lcd_Chr_Cp(':');
            break;

        case 7:
            Lcd_Chr_Cp('N'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('w'); Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('P'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('s');
            Lcd_Chr_Cp('w'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('r'); Lcd_Chr_Cp('d');
            Lcd_Chr_Cp(':');
            break;

        case 8:
            Lcd_Chr_Cp('C'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('n'); Lcd_Chr_Cp('f');
            Lcd_Chr_Cp('i'); Lcd_Chr_Cp('r');
            Lcd_Chr_Cp('m'); Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('N'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('w'); Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('P'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('s');
            break;

        case 9:
            Lcd_Chr_Cp('P'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('s');
            Lcd_Chr_Cp('w'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('r'); Lcd_Chr_Cp('d');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('S'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('v'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('d');
            break;

        case 10:
            Lcd_Chr_Cp('E'); Lcd_Chr_Cp('E');
            Lcd_Chr_Cp('P'); Lcd_Chr_Cp('R');
            Lcd_Chr_Cp('O'); Lcd_Chr_Cp('M');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('U'); Lcd_Chr_Cp('p');
            Lcd_Chr_Cp('d'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('t'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('d');
            break;

        case 11:
            Lcd_Chr_Cp('W'); Lcd_Chr_Cp('r');
            Lcd_Chr_Cp('o'); Lcd_Chr_Cp('n');
            Lcd_Chr_Cp('g'); Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('P'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('s');
            Lcd_Chr_Cp('w'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('r'); Lcd_Chr_Cp('d');
            break;

        case 12:
            Lcd_Chr_Cp('R'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('m'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('i'); Lcd_Chr_Cp('n');
            Lcd_Chr_Cp('i'); Lcd_Chr_Cp('n');
            Lcd_Chr_Cp('g'); Lcd_Chr_Cp(':');
            break;

        case 13:
            Lcd_Chr_Cp('D'); Lcd_Chr_Cp('E');
            Lcd_Chr_Cp('V'); Lcd_Chr_Cp('I');
            Lcd_Chr_Cp('C'); Lcd_Chr_Cp('E');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('L'); Lcd_Chr_Cp('O');
            Lcd_Chr_Cp('C'); Lcd_Chr_Cp('K');
            Lcd_Chr_Cp('E'); Lcd_Chr_Cp('D');
            break;

        case 14:
            Lcd_Chr_Cp('N'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('M'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('r'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('A'); Lcd_Chr_Cp('t');
            Lcd_Chr_Cp('t'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('m'); Lcd_Chr_Cp('p');
            Lcd_Chr_Cp('t'); Lcd_Chr_Cp('s');
            break;

        case 15:
            Lcd_Chr_Cp('W'); Lcd_Chr_Cp('E');
            Lcd_Chr_Cp('L'); Lcd_Chr_Cp('C');
            Lcd_Chr_Cp('O'); Lcd_Chr_Cp('M');
            Lcd_Chr_Cp('E');
            break;

        case 16:
            Lcd_Chr_Cp('A'); Lcd_Chr_Cp('c');
            Lcd_Chr_Cp('c'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('s');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('G'); Lcd_Chr_Cp('r');
            Lcd_Chr_Cp('a'); Lcd_Chr_Cp('n');
            Lcd_Chr_Cp('t'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('d');
            break;

        case 17:
            Lcd_Chr_Cp('R'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('r'); Lcd_Chr_Cp('v');
            Lcd_Chr_Cp('e'); Lcd_Chr_Cp('d');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('C'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('d'); Lcd_Chr_Cp('e');
            break;

        case 18:
            Lcd_Chr_Cp('C'); Lcd_Chr_Cp('h');
            Lcd_Chr_Cp('o'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('s'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('A'); Lcd_Chr_Cp('n');
            Lcd_Chr_Cp('o'); Lcd_Chr_Cp('t');
            Lcd_Chr_Cp('h'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('r');
            break;

        case 19:
            Lcd_Chr_Cp('N'); Lcd_Chr_Cp('o');
            Lcd_Chr_Cp('t'); Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('M'); Lcd_Chr_Cp('a');
            Lcd_Chr_Cp('t'); Lcd_Chr_Cp('c');
            Lcd_Chr_Cp('h'); Lcd_Chr_Cp('e');
            Lcd_Chr_Cp('d');
            break;

        case 20:
            Lcd_Chr_Cp('T'); Lcd_Chr_Cp('r');
            Lcd_Chr_Cp('y'); Lcd_Chr_Cp(' ');
            Lcd_Chr_Cp('A'); Lcd_Chr_Cp('g');
            Lcd_Chr_Cp('a'); Lcd_Chr_Cp('i');
            Lcd_Chr_Cp('n');
            break;
    }
}


// Clear entered password
void ClearPassword() {

    unsigned short i;

    count = 0;

    entered[0] = 0;
    entered[1] = 0;
    entered[2] = 0;
    entered[3] = 0;

    Lcd_Cmd(0xC0);

    for(i = 0; i < 16; i++)
        Lcd_Chr_Cp(' ');
}


// Display main screen
void ShowScreen() {

    Lcd_Cmd(_LCD_CLEAR);

    PrintLine(1, 3);

    ClearPassword();
}


// Display password change menu
void ShowChangeMenu() {

    Lcd_Cmd(_LCD_CLEAR);

    PrintLine(1, 4);
    PrintLine(2, 5);
}


// Handle incorrect password attempts
void WrongPassword() {

    wrongAttempts++;

    if(wrongAttempts >= 3) {

        Lcd_Cmd(_LCD_CLEAR);

        PrintLine(1, 13);
        PrintLine(2, 14);

        while(1) {

            if(RA0_bit == 1) {

                Delay_ms(20);

                if(RA0_bit == 1) {

                    asm {
                        GOTO 0
                    }
                }
            }
        }
    }

    Lcd_Cmd(_LCD_CLEAR);

    PrintLine(1, 11);
    PrintLine(2, 12);

    Lcd_Chr(2, 12, '0' + (3 - wrongAttempts));

    Delay_ms(1000);

    changeMode = 0;

    ClearPassword();
    ShowScreen();
}


void main() {

    ADCON1 = 0x06;

    TRISB = 0x00;
    PORTB = 0x00;

    TRISC0_bit = 0;
    RC0_bit = 0;

    TRISA0_bit = 1;

    count = 0;
    wrongAttempts = 0;
    changeMode = 0;

    Keypad_Init();
    Lcd_Init();

    Lcd_Cmd(_LCD_CLEAR);
    Lcd_Cmd(_LCD_CURSOR_OFF);

    LoadPassword();

    PrintLine(1, 1);

    Delay_ms(1000);

    ShowScreen();


    while(1) {

        kp = Keypad_Key_Click();

        key = 0;

        switch(kp) {

            case 1:  key = '1'; break;
            case 2:  key = '4'; break;
            case 3:  key = '7'; break;
            case 4:  key = '*'; break;

            case 5:  key = '2'; break;
            case 6:  key = '5'; break;
            case 7:  key = '8'; break;
            case 8:  key = '0'; break;

            case 9:  key = '3'; break;
            case 10: key = '6'; break;
            case 11: key = '9'; break;
            case 12: key = '#'; break;

            default: key = 0;
        }


        // Cancel and return to main screen
        if(key == '*') {

            changeMode = 0;

            ClearPassword();
            ShowScreen();
        }


        // Password change menu
        else if(changeMode == 1) {

            if(key == '1') {

                changeMode = 2;

                ClearPassword();

                Lcd_Cmd(_LCD_CLEAR);

                PrintLine(1, 6);
            }

            else if(key == '2' || key == '#') {

                changeMode = 0;

                ClearPassword();
                ShowScreen();
            }
        }


        // Confirm password with #
        else if(key == '#') {

            if(count == 4) {


                // Normal password entry mode
                if(changeMode == 0) {

                    // Open password change menu
                    if(IsMenuCode()) {

                        changeMode = 1;

                        ClearPassword();
                        ShowChangeMenu();
                    }


                    // Check master password or stored password
                    else if(IsStoredPassword() ||
                            IsMasterPassword()) {

                        Lcd_Cmd(_LCD_CLEAR);

                        PrintLine(1, 15);
                        PrintLine(2, 16);

                        RC0_bit = 1;

                        Delay_ms(3000);

                        RC0_bit = 0;

                        asm GOTO 0;
                    }


                    // Incorrect password
                    else {

                        WrongPassword();
                    }
                }


                // Verify old password
                else if(changeMode == 2) {

                    if(IsStoredPassword() || IsMasterPassword()) {

                        changeMode = 3;

                        ClearPassword();

                        Lcd_Cmd(_LCD_CLEAR);

                        PrintLine(1, 7);
                    }

                    else {

                        WrongPassword();
                    }
                }


                // Enter new password
                else if(changeMode == 3) {

                    if(IsMenuCode()) {

                        Lcd_Cmd(_LCD_CLEAR);

                        PrintLine(1, 17);
                        PrintLine(2, 18);

                        Delay_ms(1200);

                        ClearPassword();

                        Lcd_Cmd(_LCD_CLEAR);

                        PrintLine(1, 7);
                    }

                    else {

                        newPassword[0] = entered[0];
                        newPassword[1] = entered[1];
                        newPassword[2] = entered[2];
                        newPassword[3] = entered[3];

                        changeMode = 4;

                        ClearPassword();

                        Lcd_Cmd(_LCD_CLEAR);

                        PrintLine(1, 8);
                    }
                }


                // Confirm new password
                else if(changeMode == 4) {

                    if(IsNewPassword()) {

                        // Save new password permanently in EEPROM
                        WriteEEPROM(0, newPassword[0]);
                        WriteEEPROM(1, newPassword[1]);
                        WriteEEPROM(2, newPassword[2]);
                        WriteEEPROM(3, newPassword[3]);

                        Lcd_Cmd(_LCD_CLEAR);

                        PrintLine(1, 9);
                        PrintLine(2, 10);

                        Delay_ms(1500);

                        wrongAttempts = 0;
                        changeMode = 0;

                        ClearPassword();
                        ShowScreen();
                    }

                    else {

                        Lcd_Cmd(_LCD_CLEAR);

                        PrintLine(1, 19);
                        PrintLine(2, 20);

                        Delay_ms(1200);

                        changeMode = 3;

                        ClearPassword();

                        Lcd_Cmd(_LCD_CLEAR);

                        PrintLine(1, 7);
                    }
                }
            }
        }


        // Enter numeric keys
        else if(key >= '0' && key <= '9') {

            if(count < 4) {

                entered[count] = key;

                Lcd_Chr(2, count + 1, key);

                count++;
            }
        }
    }
}