#include <iostream>
#include <string>
#include <cctype>

// Quitar tildes (UTF-8 → ASCII)
std::string quitarTildes(const std::string& texto) {
  std::string res = texto;
  for (size_t i = 0; i < res.size(); ++i) {
      if (res.compare(i, 2, "á") == 0 || res.compare(i, 2, "Á") == 0)
          res.replace(i, 2, "A");
      else if (res.compare(i, 2, "é") == 0 || res.compare(i, 2, "É") == 0)
          res.replace(i, 2, "E");
      else if (res.compare(i, 2, "í") == 0 || res.compare(i, 2, "Í") == 0)
          res.replace(i, 2, "I");
      else if (res.compare(i, 2, "ó") == 0 || res.compare(i, 2, "Ó") == 0)
          res.replace(i, 2, "O");
      else if (res.compare(i, 2, "ú") == 0 || res.compare(i, 2, "Ú") == 0)
          res.replace(i, 2, "U");
  }
  return res;
}

// Metodo para agrupar el texto por letras en la clave
std::string agruparPorClave(const std::string& texto, size_t tam_clave) {
  std::string limpio;
  std::string resultado;

  // 1. Quitamos espacios
  for (char c : texto) {
      if (std::isalpha(static_cast<unsigned char>(c))) {
        limpio += c;
      }
  }

  // 2. Agrupamos cada tam_clave letras
  for (size_t i = 0; i < limpio.size(); ++i) {
      if (i > 0 && i % tam_clave == 0) {
        resultado += ' ';
      }
      resultado += limpio[i];
  }

  return resultado;
}



// Cifrado
std::string cifrarVigenere(const std::string& mensaje, const std::string& clave) {
  std::string cifrado;
  int r = clave.size();
  int j = 0;

  for (char c : mensaje) {
    if (std::isalpha(static_cast<unsigned char>(c))) {
      char M = std::toupper(c);
      char K = std::toupper(clave[j % r]);

      int Ci = (M - 'A' + K - 'A') % 26;
      cifrado += char(Ci + 'A');
      j++;
    } else {
      cifrado += c;
    }
  }
  return cifrado;
}

// Descifrado
std::string descifrarVigenere(const std::string& cifrado, const std::string& clave) {
  std::string mensaje;
  int r = clave.size();
  int j = 0;

  for (char c : cifrado) {
    if (std::isalpha(static_cast<unsigned char>(c))) {
      char C = std::toupper(c);
      char K = std::toupper(clave[j % r]);

      int Mi = (C - 'A' - (K - 'A') + 26) % 26;
      mensaje += char(Mi + 'A');
      j++;
    } else {
      mensaje += c;
    }
  }
  return mensaje;
}

int main() {
  std::string mensaje, clave;

  std::cout << "Introduzca el mensaje: ";
  std::getline(std::cin, mensaje);

  std::cout << "Introduzca la clave: ";
  std::getline(std::cin, clave);

  mensaje = quitarTildes(mensaje);
  clave   = quitarTildes(clave);

  std::string cifrado = cifrarVigenere(mensaje, clave);
  std::string descifrado = descifrarVigenere(cifrado, clave);

  std::string cifrado_formateado = agruparPorClave(cifrado, clave.size());

  std::cout << "\nMensaje cifrado: " << cifrado_formateado << std::endl;
  std::cout << "Mensaje descifrado: " << descifrado << std::endl;

  return 0;
}
