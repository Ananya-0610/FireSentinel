
#include <SoftwareSerial.h>
#include <EEPROM.h>

// GSM communication
// Arduino D10 = RX, D11 = TX
SoftwareSerial gsm(10, 11);

#define TOTAL_NUMBERS 5
#define EEPROM_START 0
#define SLOT_SIZE 16

// Enter YOUR PERSONAL PHONE NUMBER here
const char ADMIN_NUMBER[] = "+91xxxxxxxxxx";

String incomingNumber = "";
bool waitingForSMSBody = false;


// =================================
// EEPROM: READ PHONE NUMBER
// =================================

String readNumber(int slot) {
  char number[SLOT_SIZE];

  for (int i = 0; i < SLOT_SIZE; i++) {
    number[i] = EEPROM.read(
      EEPROM_START + slot * SLOT_SIZE + i
    );
  }

  number[SLOT_SIZE - 1] = '\0';

  return String(number);
}


// =================================
// EEPROM: SAVE PHONE NUMBER
// =================================

void saveNumber(int slot, String number) {
  number.trim();

  for (int i = 0; i < SLOT_SIZE; i++) {
    char c = (i < number.length())
             ? number[i] : '\0';

    EEPROM.update(
      EEPROM_START + slot * SLOT_SIZE + i,
      c
    );
  }
}


// =================================
// VALIDATE PHONE NUMBER
// =================================

bool validNumber(String number) {
  if (number.startsWith("+")) {
    number.remove(0, 1);
  }

  if (number.length() < 10 ||
      number.length() > 15) {
    return false;
  }

  for (int i = 0; i < number.length(); i++) {
    if (!isDigit(number[i])) {
      return false;
    }
  }

  return true;
}


// =================================
// SEND SMS
// =================================

bool sendSMS(String number, String message) {

  gsm.println("AT+CMGF=1");
  delay(500);

  gsm.print("AT+CMGS=\"");
  gsm.print(number);
  gsm.println("\"");

  unsigned long start = millis();
  bool promptReceived = false;

  while (millis() - start < 10000) {
    if (gsm.available()) {
      char c = gsm.read();

      if (c == '>') {
        promptReceived = true;
        break;
      }
    }
  }

  if (!promptReceived) {
    Serial.println("SMS prompt timeout");
    return false;
  }

  gsm.print(message);
  gsm.write(26);

  start = millis();
  bool success = false;

  while (millis() - start < 30000) {
    if (gsm.available()) {
      String response = gsm.readStringUntil('\n');
      response.trim();

      Serial.println(response);

      if (response.startsWith("+CMGS:")) {
        success = true;
      }

      if (response == "ERROR") {
        return false;
      }

      if (response == "OK" && success) {
        return true;
      }
    }
  }

  return false;
}


// =================================
// SEND SMS TO ALL FIVE CONTACTS
// =================================

void sendAll(String message) {

  for (int i = 0; i < TOTAL_NUMBERS; i++) {

    String number = readNumber(i);

    if (validNumber(number)) {

      Serial.print("Sending SMS to contact ");
      Serial.println(i + 1);

      sendSMS(number, message);
      delay(2000);
    }
  }
}


// =================================
// MAKE CALL TO ONE CONTACT
// =================================

void makeCall(int slot) {

  if (slot < 0 || slot >= TOTAL_NUMBERS) {
    Serial.println("Invalid contact slot");
    return;
  }

  String number = readNumber(slot);
  number.trim();

  if (!validNumber(number)) {
    Serial.println("Contact not saved");
    sendSMS(incomingNumber,
            "Contact not saved or invalid");
    return;
  }

  Serial.print("Calling contact ");
  Serial.println(slot + 1);

  gsm.print("ATD");
  gsm.print(number);
  gsm.println(";");

  delay(1000);

  Serial.println("Call initiated");

  unsigned long startTime = millis();

  while (millis() - startTime < 20000) {

    while (gsm.available()) {
      Serial.write(gsm.read());
    }
  }

  // End call
  gsm.println("ATH");
  delay(1000);

  Serial.println("Call ended");

  sendSMS(incomingNumber,
          "Call attempt completed for contact "
          + String(slot + 1));
}


// =================================
// CALL ALL FIVE CONTACTS
// =================================

void callAll() {

  for (int i = 0; i < TOTAL_NUMBERS; i++) {

    if (validNumber(readNumber(i))) {

      makeCall(i);
      delay(2000);
    }
  }
}


// =================================
// DISPLAY ALL SAVED NUMBERS
// =================================

void readAllNumbers() {

  for (int i = 0; i < TOTAL_NUMBERS; i++) {

    Serial.print("Contact ");
    Serial.print(i + 1);
    Serial.print(": ");

    Serial.println(readNumber(i));
  }
}


// =================================
// PROCESS SMS COMMANDS
// =================================


void processCommand(String command) {

  command.trim();

  Serial.print("Received: ");
  Serial.println(command);

  // SAVE OR UPDATE CONTACT
  for (int i = 1; i <= TOTAL_NUMBERS; i++) {

    String setCommand = "SETNUM" + String(i) + ",";
    String updateCommand = "UPDATENUM" + String(i) + ",";

    if (command.startsWith(setCommand) ||
        command.startsWith(updateCommand)) {

      int comma = command.indexOf(',');
      String number = command.substring(comma + 1);
      number.trim();

      if (!validNumber(number)) {
        sendSMS(incomingNumber, "Invalid phone number");
        return;
      }

      saveNumber(i - 1, number);

      sendSMS(incomingNumber,
              "Contact " + String(i) + " saved successfully");
      return;
    }
  }

  // READ CONTACTS
  if (command == "READNUM") {

    String result = "Saved Contacts:\n";

    for (int i = 0; i < TOTAL_NUMBERS; i++) {
      String number = readNumber(i);

      if (!validNumber(number)) {
        number = "Empty";
      }

      result += String(i + 1) + ": " + number + "\n";
    }

    sendSMS(incomingNumber, result);
    return;
  }

  // DELETE CONTACT
  for (int i = 1; i <= TOTAL_NUMBERS; i++) {

    if (command == "DELETENUM" + String(i)) {
      saveNumber(i - 1, "");
      sendSMS(incomingNumber, "Contact deleted");
      return;
    }
  }

  // SWAP CONTACTS
  if (command.startsWith("SWAP,")) {

    int firstComma = command.indexOf(',');
    int secondComma = command.indexOf(',', firstComma + 1);

    if (secondComma > 0) {

      int a = command.substring(firstComma + 1, secondComma).toInt();
      int b = command.substring(secondComma + 1).toInt();

      if (a >= 1 && a <= 5 && b >= 1 && b <= 5) {

        String temp = readNumber(a - 1);

        saveNumber(a - 1, readNumber(b - 1));
        saveNumber(b - 1, temp);

        sendSMS(incomingNumber, "Contacts swapped");
        return;
      }
    }

    sendSMS(incomingNumber, "Invalid SWAP command");
    return;
  }

  // CALL CONTACTS
  if (command.startsWith("CALL,")) {

    String target = command.substring(5);
    target.trim();

    if (target == "ALL") {
      callAll();
      return;
    }

    int slot = target.toInt();

    if (slot >= 1 && slot <= 5) {
      makeCall(slot - 1);
      return;
    }

    sendSMS(incomingNumber, "Invalid CALL command");
    return;
  }

  // HELP
  if (command == "HELP") {

    sendSMS(incomingNumber,
      "Commands: SETNUM1,number; READNUM; "
      "CALL,1; CALL,ALL; SWAP,1,5; DELETENUM1");

    return;
  }

  // ALL OTHER MESSAGES ARE FORWARDED
  Serial.println("Broadcasting message to all contacts");

  sendAll(command);

  sendSMS(incomingNumber, "Message forwarded to saved contacts");
}
 
void readGSM() {

  while (gsm.available()) {

    String line = gsm.readStringUntil('\n');
    line.trim();

    if (line.startsWith("+CMT:")) {

      int firstQuote = line.indexOf('"');
      int secondQuote = line.indexOf('"', firstQuote + 1);

      if (firstQuote >= 0 && secondQuote > firstQuote) {

        incomingNumber = line.substring(
          firstQuote + 1, secondQuote
        );

        waitingForSMSBody = true;
      }
    }

    else if (waitingForSMSBody && line.length() > 0) {

      waitingForSMSBody = false;

      Serial.print("SMS received from: ");
      Serial.println(incomingNumber);

      if (incomingNumber == ADMIN_NUMBER) {
        processCommand(line);
      }
      else {
        Serial.println("Unauthorized sender rejected");
      }

      incomingNumber = "";
    }
  }
}


// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(9600);
  gsm.begin(9600);

  gsm.setTimeout(1000);

  delay(3000);

  Serial.println("SIM800C GSM SYSTEM STARTING");

  gsm.println("AT");
  delay(1000);

  gsm.println("ATE0");
  delay(500);

  gsm.println("AT+CMGF=1");
  delay(500);

  gsm.println("AT+CNMI=2,2,0,0,0");
  delay(500);

  Serial.println("GSM SYSTEM READY");
  Serial.println("Waiting for SMS commands...");
}





// =================================
// MAIN LOOP
// =================================

void loop() {

  readGSM();
}
