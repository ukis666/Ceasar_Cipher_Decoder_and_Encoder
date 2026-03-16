# Ceasar_Cipher_Decoder_and_Encoder

Linux terminalinde çalışan Caesar Cipher (şifreleme/çözme) uygulaması.

## Özellikler

- Tamamen terminal tabanlı akış (Linux uyumlu)
- Metni direkt konsoldan alır (zorunlu dosya bağımlılığı yok)
- Encode için pozitif/negatif/büyük kaydırma desteği
- Decode için 26 olası varyantı listeler
- Büyük-küçük harf korunur, harf dışı karakterler aynen bırakılır

## Derleme

```bash
make
```

Alternatif olarak doğrudan GCC:

```bash
gcc -Wall -Wextra -pedantic -std=c11 -o sifreleyici sifreleyicim/sifreleyicim1/sifreleyici.c
```

## Çalıştırma

```bash
./sifreleyici
```
