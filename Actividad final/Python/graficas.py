
import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

carpeta = Path(__file__).parent

# Leer archivo CSV
datos = pd.read_csv(carpeta / "datos_ambientales.csv")

# Combinar fecha y hora
datos["Tiempo"] = pd.to_datetime(
    datos["Fecha"] + " " + datos["Hora"]
)

# Crear graficas
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(12, 8))

# Humedad relativa
ax1.plot(
    datos["Tiempo"],
    datos["Humedad"],
    color="blue",
    marker="o",
    markersize=3
)

ax1.set_title("Humedad relativa ambiental")
ax1.set_ylabel("Humedad (%)")
ax1.set_ylim(0, 100)
ax1.grid(True)

# Temperatura
ax2.plot(
    datos["Tiempo"],
    datos["Temperatura"],
    color="red",
    marker="o",
    markersize=3
)

ax2.set_title("Temperatura ambiental")
ax2.set_ylabel("Temperatura (°C)")
ax2.set_xlabel("Fecha y hora")
ax2.set_ylim(0, 60)
ax2.grid(True)

if datos["Humedad"].notna().sum() == 0:
    ax1.text(
        0.5, 0.5, "Sin mediciones validas",
        transform=ax1.transAxes,
        ha="center"
    )

if datos["Temperatura"].notna().sum() == 0:
    ax2.text(
        0.5, 0.5, "Sin mediciones validas",
        transform=ax2.transAxes,
        ha="center"
    )

fig.autofmt_xdate()
plt.tight_layout()

# Guardar imagen
plt.savefig(
    carpeta / "graficas_ambientales.png",
    dpi=300
)

plt.show()
