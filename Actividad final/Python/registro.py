
import serial
import csv
from datetime import datetime
from pathlib import Path

# Configuracion del puerto serial
PUERTO = "COM3"
BAUDIOS = 9600

# Archivo para las mediciones ambientales
ARCHIVO = Path(__file__).parent / "datos_ambientales.csv"

try:
    with serial.Serial(PUERTO, BAUDIOS, timeout=5) as stm32:

        print("Conexion establecida con el STM32")
        print("Recibiendo datos ambientales...")
        print("Presiona Ctrl+C para finalizar")

        nuevo = not ARCHIVO.exists() or ARCHIVO.stat().st_size == 0

        with open(ARCHIVO, "a", newline="", encoding="utf-8") as archivo:

            escritor = csv.writer(archivo)

            if nuevo:
                escritor.writerow([
                    "Fecha",
                    "Hora",
                    "ADC_Humedad",
                    "ADC_Temperatura",
                    "Humedad",
                    "Temperatura"
                ])

            while True:

                trama = stm32.readline()

                if not trama.endswith(b"\n"):
                    continue

                linea = trama.decode(
                    "ascii", errors="replace"
                ).strip()

                datos = linea.split(",")

                if len(datos) != 4:
                    continue

                try:
                    adc_h, adc_t, hr, temp = map(int, datos)

                except ValueError:
                    continue

                if not (0 <= adc_h <= 4095 and
                        0 <= adc_t <= 4095):
                    continue

                # Convertir a unidades ambientales
                humedad = hr / 100 if 2000 <= hr <= 9000 else None
                temperatura = temp / 100 if 0 <= temp <= 6000 else None

                ahora = datetime.now()

                fecha = ahora.strftime("%Y-%m-%d")
                hora = ahora.strftime("%H:%M:%S")

                escritor.writerow([
                    fecha,
                    hora,
                    adc_h,
                    adc_t,
                    humedad,
                    temperatura
                ])

                archivo.flush()

                texto_h = (
                    f"{humedad:.2f} %"
                    if humedad is not None
                    else "Fuera de rango"
                )

                texto_t = (
                    f"{temperatura:.2f} C"
                    if temperatura is not None
                    else "Fuera de rango"
                )

                print(f"{fecha} {hora} | "
                      f"Humedad: {texto_h} | "
                      f"Temperatura: {texto_t}")

except KeyboardInterrupt:
    print("\nRegistro finalizado correctamente.")

except serial.SerialException as error:
    print(f"Error de comunicacion: {error}")
