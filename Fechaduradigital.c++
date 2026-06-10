// Corrigido e organizado: Sistema de Tranca com LCD, Teclado e Motor de Passo (com EEPROM e confirmação de nova senha)

#include <LiquidCrystal_I2C.h>  // Biblioteca para controle de LCD via I2C
#include <Stepper.h>            // Biblioteca para controle de motor de passo
#include <EEPROM.h>             // Biblioteca para leitura/gravação em memória EEPROM
#include <Keypad.h>             // Biblioteca para leitura de teclado matricial
#include <Wire.h>               // Comunicação I2C

const int stepsPerRevolution = 450; // Quantidade de passos para uma volta completa no motor

// Inicialização do LCD e do motor de passo
LiquidCrystal_I2C lcd(0x27, 16, 2);
//14 e 13 novo motor

// Configuração do teclado matricial (4x4)
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {23, 25, 26, 27};
byte colPins[COLS] = {32, 33, 18, 19};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Vetores de senhas e controle de entrada
int mainPassword[4];       // Senha principal salva na EEPROM
int keyword[4] = {8,0,3,0}; // Palavra-chave fixa para alterar senha
int tempInput[4];          // Armazena os dígitos digitados temporariamente
int confirmInput[4];       // Armazena confirmação da nova senha
int inputIndex = 0;        // Índice atual de entrada

// Variáveis de estado do sistema
int mode = 0;              // 0 = idle, 1 = desbloqueio, 2 = trocar senha, 3 = nova senha, 4 = confirmar senha
int attempts = 0;          // Contador de tentativas incorretas
bool locked = false;       // Indica se o sistema está bloqueado por muitas tentativas

void setup() {
  pinMode(4, OUTPUT); // LED para erro
  pinMode(5, OUTPUT); // LED para sucesso
  pinMode(14, OUTPUT); // ponta vermelha 
  pinMode(13, OUTPUT); // ponta preta
 

  Serial.begin(115200); // Inicializa comunicação serial

  loadPasswordFromEEPROM(); // Carrega senha da memória EEPROM
}

void loop() {
  char key = keypad.getKey(); // Lê tecla pressionada
  if (!key || locked) return; // Ignora se nenhuma tecla ou se sistema bloqueado

  // Tecla A: retorna ao menu principal
  if (key == 'A') {
    lcd.init();
    lcd.backlight();
    showMenu();
    mode = 0;
    inputIndex = 0;
  }
  // Evita múltiplos if independentes, que seriam todos avaliados mesmo quando um já for verdadeiro.
  // Tecla B: inicia processo para trocar senha
  else if (key == 'B') {
    lcd.init();
    lcd.backlight();
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Palavra Chave:");
    mode = 2;
    inputIndex = 0;
  }
  // Tecla C: inicia tentativa de desbloqueio
  else if (key == 'C') {
    lcd.init();
    lcd.backlight();
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Digite a Senha:");
    mode = 1;
    inputIndex = 0;
  }
  // Tecla *: apaga último dígito digitado
  else if (key == '*') {
    if (inputIndex > 0) {
      inputIndex--;
      lcd.setCursor(inputIndex,1);
      lcd.print(" ");
      lcd.setCursor(inputIndex,1);
    }
  }
  // Digitos de 0 a 9
  else if (isdigit(key) && inputIndex < 4) {
    int digit = key - '0';
    lcd.setCursor(inputIndex,1);
    lcd.print("*"); // Mostra * em vez do número digitado

    // Armazena o número digitado dependendo do modo
    if (mode == 1 || mode == 2 || mode == 3) tempInput[inputIndex] = digit;
    else if (mode == 4) confirmInput[inputIndex] = digit;

    inputIndex++;
  }
  // Tecla D: confirma entrada de senha
  else if (key == 'D') {
    if (inputIndex != 4) return; // Garante que 4 dígitos foram inseridos

    // Verifica senha para desbloqueio
    if (mode == 1) {
      if (checkPassword(tempInput, mainPassword)) {
        successUnlock();
        attempts = 0;
      } else {
        lcd.clear();
        lcd.print("Incorreta");
        lcd.setCursor(0,1);
        lcd.print("Tentativas: ");
        lcd.print(3 - (attempts + 1));
        delay(1500);
        errorFeedback();
        if (++attempts >= 3) {
          locked = true;
          lcd.clear();
          lcd.print("Sistema Bloq.");
        }
      }
    }
    // Verifica palavra-chave para iniciar troca de senha
    else if (mode == 2) {
      if (checkPassword(tempInput, keyword)) {
        lcd.clear();
        lcd.print("Nova Senha:");
        mode = 3;
      } else {
        errorFeedback();
        mode = 0;
      }
      inputIndex = 0;
    }
    // Primeira entrada da nova senha
    else if (mode == 3) {
      lcd.clear();
      lcd.print("Confirmar Senha:");
      mode = 4;
      inputIndex = 0;
    }
    // Confirmação da nova senha
    else if (mode == 4) {
      if (checkPassword(tempInput, confirmInput)) {
        for (int i = 0; i < 4; i++) {
          mainPassword[i] = tempInput[i];
          EEPROM.write(i, mainPassword[i]); // Salva nova senha na EEPROM
        }
        lcd.clear();
        lcd.print("Senha alterada");
        delay(1500);
        showMenu();
        mode = 0;
      } else {
        lcd.clear();
        lcd.print("Nao confere");
        delay(1500);
        lcd.clear();
        lcd.print("Nova Senha:");
        mode = 3;
      }
      inputIndex = 0;
    }
  }
}

// Exibe o menu principal no LCD
void showMenu() {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("B:Trocar a Senha");
  lcd.setCursor(0,1);
  lcd.print("C: Abrir a Porta");
}

// Verifica se duas senhas são iguais
bool checkPassword(int* input, int* reference) {
  for (int i = 0; i < 4; i++) {
    if (input[i] != reference[i]) return false;
  }
  return true;
}

// Executa sequência de sucesso ao desbloquear
void successUnlock() {
  lcd.clear();
  lcd.print("Acesso Liberado");
  digitalWrite(5, HIGH);
  digitalWrite(13, HIGH);
  digitalWrite(14, LOW);
  delay(2000);
  digitalWrite(14, HIGH);
  digitalWrite(13, LOW);
  digitalWrite(5, LOW);
  delay(2000);
  lcd.clear();
  lcd.noBacklight();
}

// Mostra mensagem de erro e acende LED vermelho
void errorFeedback() {
  lcd.clear();
  lcd.print("Senha Incorreta");
  digitalWrite(4, HIGH);
  delay(2000);
  digitalWrite(4, LOW);
  lcd.clear();
  lcd.noBacklight();
}

// Carrega senha principal da memória EEPROM
void loadPasswordFromEEPROM() {
  for (int i = 0; i < 4; i++) {
    mainPassword[i] = EEPROM.read(i);
    if (mainPassword[i] > 9 || mainPassword[i] < 0) mainPassword[i] = i + 1; // fallback padrão se valor inválido
  }
}
