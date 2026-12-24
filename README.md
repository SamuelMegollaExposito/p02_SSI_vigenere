# Práctica 2: cifrado de Vigenère

Implementación en C++ del **cifrado de Vigenère**, un cifrado de sustitución polialfabético. Práctica de la asignatura **Seguridad en Sistemas Informáticos (SSI)** de la Universidad de La Laguna.

## Cómo funciona

Cada letra se representa con un número, de A = 0 a Z = 25. La clave se repite hasta cubrir todas las letras del mensaje:

```text
Cifrado:    C = (M + K) mod 26
Descifrado: M = (C - K) mod 26
```

Antes de cifrar:

- Las vocales con tilde se sustituyen por la vocal sin tilde.
- De la clave solo se usan las letras. Si no tiene ninguna, el programa muestra un error.

El mensaje cifrado se muestra en mayúsculas, solo con letras y en bloques del tamaño de la clave.

## Compilación y ejecución

```bash
g++ -std=c++17 -Wall -Wextra -o vigenere main.cpp
./vigenere
```

## Ejemplo

```text
Introduzca el mensaje: ATTACKATDAWN
Introduzca la clave: LEMON

Mensaje cifrado: LXFOP VEFRN HR
Mensaje descifrado: ATTACKATDAWN
```

## Limitaciones

- Se usa el alfabeto inglés de 26 letras. La `ñ` y la `ü` no se cifran y no aparecen en el mensaje cifrado que se muestra.
- Las vocales con tilde se reconocen en UTF-8.
- Es un cifrado histórico, vulnerable al análisis de frecuencias; no sirve para proteger información real.

## Autor

Samuel Megolla Expósito
