/**
 * @file main.cpp
 * @brief Práctica 2 de SSI: cifrado de Vigenère.
 * @details Cifra y descifra un mensaje con una clave usando el alfabeto inglés (A-Z).
 * @author Samuel Megolla Expósito
 */

#include <iostream>
#include <string>
#include <cctype>

/**
 * @brief Sustituye las vocales con tilde por su mayúscula sin tilde.
 * @param texto Texto en UTF-8.
 * @return Texto sin tildes. La ñ y la ü no se modifican.
 */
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

/**
 * @brief Conserva solo las letras (A-Z, a-z) de un texto.
 * @param texto Texto original.
 * @return Texto sin espacios, números ni signos.
 */
std::string soloLetras(const std::string& texto) {
  std::string letras;
  for (char c : texto) {
      if (std::isalpha(static_cast<unsigned char>(c))) {
        letras += c;
      }
  }
  return letras;
}

/**
 * @brief Agrupa las letras de un texto en bloques del tamaño de la clave.
 * @param texto Texto a agrupar.
 * @param tam_clave Número de letras por bloque.
 * @return Letras del texto en bloques separados por espacios.
 */
std::string agruparPorClave(const std::string& texto, size_t tam_clave) {
  std::string resultado;

  // 1. Quitamos todo lo que no sean letras
  std::string limpio = soloLetras(texto);

  // 2. Agrupamos cada tam_clave letras
  for (size_t i = 0; i < limpio.size(); ++i) {
      if (i > 0 && i % tam_clave == 0) {
        resultado += ' ';
      }
      resultado += limpio[i];
  }

  return resultado;
}


/**
 * @brief Cifra un mensaje: C = (M + K) mod 26.
 * @param mensaje Mensaje original.
 * @param clave Clave formada solo por letras y no vacía.
 * @return Mensaje cifrado en mayúsculas. Lo que no son letras se copia sin cambios.
 */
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

/**
 * @brief Descifra un mensaje: M = (C - K) mod 26.
 * @param cifrado Mensaje cifrado.
 * @param clave Clave usada para cifrar, solo con letras y no vacía.
 * @return Mensaje descifrado en mayúsculas.
 */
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

/**
 * @brief Pide un mensaje y una clave, y muestra el cifrado y el descifrado.
 * @return 0 si todo es correcto, 1 si la clave no contiene ninguna letra.
 */
int main() {
  std::string mensaje, clave;

  std::cout << "Introduzca el mensaje: ";
  std::getline(std::cin, mensaje);

  std::cout << "Introduzca la clave: ";
  std::getline(std::cin, clave);

  mensaje = quitarTildes(mensaje);
  clave   = soloLetras(quitarTildes(clave));

  if (clave.empty()) {
    std::cerr << "Error: la clave debe contener al menos una letra" << std::endl;
    return 1;
  }

  std::string cifrado = cifrarVigenere(mensaje, clave);
  std::string descifrado = descifrarVigenere(cifrado, clave);

  std::string cifrado_formateado = agruparPorClave(cifrado, clave.size());

  std::cout << "\nMensaje cifrado: " << cifrado_formateado << std::endl;
  std::cout << "Mensaje descifrado: " << descifrado << std::endl;

  return 0;
}
