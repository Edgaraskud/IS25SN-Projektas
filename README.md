# Trūkstamų darbuotojų paieškos sistema

## Projekto tikslas

Sukurti C++ konsolinę programą, skirtą degalinės darbuotojų valdymui ir trūkstamos pamainos kandidatų paieškai.

## Temos aprašymas

Programa leidžia saugoti darbuotojų informaciją, peržiūrėti darbuotojus, redaguoti jų duomenis, šalinti darbuotojus bei ieškoti galimų kandidatų trūkstamai pamainai užpildyti.

## Programos funkcionalumas

- Rodyti visus darbuotojus
- Ieškoti darbuotojo pagal vardą
- Pridėti naują darbuotoją
- Redaguoti darbuotojo duomenis
- Pašalinti darbuotoją
- Ieškoti kandidatų trūkstamai pamainai
- Rikiuoti darbuotojus pagal mėnesio valandas
- Rikiuoti darbuotojus pagal ID
- Rodyti statistiką
- Išsaugoti duomenis faile

## Naudojami failai

### darbuotojai.txt

Tekstinis failas, kuriame saugomi darbuotojų duomenys.

Formato pavyzdys:

1;Jonas;Operatorius;132;160;1

Kur:

- ID
- Vardas
- Pareigos
- Mėnesio valandos
- Maksimalus valandų limitas
- Ar darbuotojas laisvas (1 - taip, 0 - ne)

## Programos paleidimas

1. Atidaryti projektą CLion aplinkoje.
2. Įsitikinti, kad failas darbuotojai.txt yra projekto kataloge.
3. Paleisti programą.
4. Naudotis meniu pasirinkimais.

## Papildomos funkcijos

### Kandidatų paieška

Leidžia surasti darbuotojus, kurie:
- yra laisvi;
- neviršys mėnesio valandų limito;
- atitinka pasirinktas pareigas.

### Duomenų rikiavimas

- pagal mėnesio valandas;
- pagal darbuotojo ID.

### Statistikos skaičiavimas

Programa apskaičiuoja:
- bendrą darbuotojų skaičių;
- laisvų darbuotojų skaičių;
- užimtų darbuotojų skaičių;
- vidutinį mėnesio valandų skaičių.