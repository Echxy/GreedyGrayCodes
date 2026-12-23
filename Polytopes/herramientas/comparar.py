#!/usr/bin/env python3
"""Compara branching lineal y binario: corre las mediciones y genera tablas y gráficos.

Uso (desde cualquier carpeta):
    python herramientas/comparar.py                 todo (unos minutos)
    python herramientas/comparar.py --rapido        prueba corta para ver que funciona
    python herramientas/comparar.py --solo tamano   un experimento: densidad, tamano o arboles
    python herramientas/comparar.py --solo-graficos rehace tablas y gráficos sin medir
    python herramientas/comparar.py --desde-cero    borra las mediciones anteriores y mide de nuevo

Cada medición se guarda en datos.csv apenas termina. Si se corta o se agregan puntos a la
configuración, al volver a correr solo se mide lo que falta.
Nunca se guardan listas de árboles. Los gráficos requieren matplotlib (pip install matplotlib).
"""
import argparse
import csv
import platform
import subprocess
import sys
from datetime import datetime
from pathlib import Path
from statistics import median

# =============================== CONFIGURACIÓN ===============================
# Experimentos 1a y 1b: cantidad de árboles fija. Cada repetición usa otro grafo aleatorio
# (semillas 1, 2, 3...), y las dos versiones reciben siempre los mismos grafos.
# Experimento 2: un único grafo; se mide el tiempo acumulado al llegar a cada cantidad.
COMPLETA = {
    "repeticiones": 3,
    "densidad": {"n": 300, "p": [0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0], "arboles": 10_000},
    "tamano":   {"p": 0.5, "n": [100, 200, 300, 400, 500, 600, 700, 800], "arboles": 10_000},
    "arboles":  {"n": 200, "p": 0.5, "semilla": 1, "arboles": [100_000 * i for i in range(1, 11)]},
}
RAPIDA = {
    "repeticiones": 2,
    "densidad": {"n": 100, "p": [0.2, 0.6, 1.0], "arboles": 1_000},
    "tamano":   {"p": 0.5, "n": [50, 100, 200], "arboles": 1_000},
    "arboles":  {"n": 100, "p": 0.5, "semilla": 1, "arboles": [2_000, 4_000, 6_000, 8_000]},
}
# =============================================================================

RAIZ = Path(__file__).resolve().parent.parent  # carpeta Polytopes/
FUENTES = ["herramientas/medir.cpp", "src/graph.cpp", "src/branching.cpp",
           "src/algoritmo.cpp", "src/branching_binario.cpp"]
VERSIONES = ["lineal", "binario"]
COLUMNAS = ["version", "grafo", "pedido", "repeticion",
            "n", "m", "arboles", "segundos", "bytes_algoritmo", "bytes_grafo"]


def compilar():
    (RAIZ / "bin").mkdir(exist_ok=True)
    print("Compilando medir...")
    subprocess.run(["g++", "-O3", "-std=c++17", "-Iinclude", *FUENTES, "-o", "bin/medir"],
                   cwd=RAIZ, check=True)
    exe = RAIZ / "bin" / "medir"
    return exe if exe.exists() else exe.with_suffix(".exe")


def corridas(cfg, exp):
    """Lista de (x, grafo, pedido, repeticion). 'grafo' y 'pedido' son argumentos de medir."""
    c, reps = cfg[exp], range(1, cfg["repeticiones"] + 1)
    if exp == "densidad":
        return [(p, f"er {c['n']} {p} {r}", str(c["arboles"]), r) for p in c["p"] for r in reps]
    if exp == "tamano":
        return [(n, f"er {n} {c['p']} {r}", str(c["arboles"]), r) for n in c["n"] for r in reps]
    pedido = ",".join(map(str, c["arboles"]))
    return [(None, f"er {c['n']} {c['p']} {c['semilla']}", pedido, r) for r in reps]


def leer(ruta):
    """{(version, grafo, pedido, repeticion): [filas]}"""
    datos = {}
    if ruta.exists():
        lineas = ruta.read_text(encoding="utf-8").splitlines(keepends=True)
        if lineas and not lineas[-1].endswith("\n"):
            lineas.pop()  # línea cortada a la mitad por una interrupción
        for fila in csv.DictReader(lineas):
            clave = (fila["version"], fila["grafo"], fila["pedido"], int(fila["repeticion"]))
            datos.setdefault(clave, []).append(fila)
    # Una medición cortada a medias se descarta y se repite
    return {k: v for k, v in datos.items() if len(v) == len(k[2].split(","))}


def medir(cfg, experimentos, ruta, desde_cero):
    exe = compilar()
    datos = leer(ruta)
    if desde_cero:  # se descartan solo las mediciones de los experimentos elegidos
        borrar = {(g, k) for exp in experimentos for _, g, k, _ in corridas(cfg, exp)}
        datos = {c: filas for c, filas in datos.items() if (c[1], c[2]) not in borrar}
    pendientes = []
    for exp in experimentos:
        for i, (_, grafo, pedido, rep) in enumerate(corridas(cfg, exp)):
            # Se alterna cuál versión va primero, para no favorecer a ninguna
            for version in (VERSIONES if i % 2 == 0 else VERSIONES[::-1]):
                clave = (version, grafo, pedido, rep)
                if clave not in datos and clave not in pendientes:
                    pendientes.append(clave)

    ruta.parent.mkdir(parents=True, exist_ok=True)
    with open(ruta, "w", newline="", encoding="utf-8") as f:
        escritor = csv.DictWriter(f, COLUMNAS)
        escritor.writeheader()
        for filas in datos.values():
            escritor.writerows(filas)
        f.flush()
        print(f"Mediciones: {len(pendientes)} por hacer, {len(datos)} ya guardadas")
        for i, clave in enumerate(pendientes, 1):
            version, grafo, pedido, rep = clave
            r = subprocess.run([str(exe), version, *grafo.split(), pedido],
                               capture_output=True, text=True)
            if r.returncode != 0:
                print(f"[{i}/{len(pendientes)}] {version} {grafo}: se omite ({r.stderr.strip()})")
                continue
            for linea in r.stdout.split():
                escritor.writerow(dict(zip(COLUMNAS, [*clave, *linea.split(",")])))
            f.flush()
            print(f"[{i}/{len(pendientes)}] {version:8} {grafo:18} {float(linea.split(',')[3]):8.3f} s",
                  flush=True)


def resumir(cfg, exp, datos):
    """Una fila por punto: mediana, mínimo y máximo entre repeticiones de cada versión."""
    grupos = {}
    for x, grafo, pedido, rep in corridas(cfg, exp):
        pares = [datos.get((v, grafo, pedido, rep)) for v in VERSIONES]
        if None in pares:
            continue  # solo se usan repeticiones medidas con las dos versiones
        for v, filas in zip(VERSIONES, pares):
            for fila in filas:
                punto = int(fila["arboles"]) if x is None else x
                grupos.setdefault(punto, {}).setdefault(v, []).append(fila)
    resumen = []
    for x, porVersion in sorted(grupos.items()):
        una = porVersion["lineal"]
        r = {"x": x, "n": int(una[0]["n"]), "arboles": int(una[0]["arboles"]),
             "m": round(median(int(f["m"]) for f in una)), "repeticiones": len(una),
             "grafo_kb": median(int(f["bytes_grafo"]) for f in una) / 1e3}
        for v in VERSIONES:
            t = [float(f["segundos"]) for f in porVersion[v]]
            b = [int(f["bytes_algoritmo"]) / 1e3 for f in porVersion[v]]
            r.update({f"t_{v}": median(t), f"t_{v}_min": min(t), f"t_{v}_max": max(t),
                      f"mem_{v}": median(b), f"mem_{v}_min": min(b), f"mem_{v}_max": max(b)})
        r["mejora"] = r["t_lineal"] / r["t_binario"]
        resumen.append(r)
    return resumen


def miles(k):
    return f"{k:,}".replace(",", " ")


def descripcion(cfg, exp):
    c = cfg[exp]
    if exp == "densidad":
        return (f"Efecto de la densidad (n = {c['n']}, {miles(c['arboles'])} árboles)", "p")
    if exp == "tamano":
        return (f"Efecto del tamaño (p = {c['p']}, {miles(c['arboles'])} árboles)", "Vértices n")
    return (f"Efecto de la cantidad de árboles (un grafo G({c['n']}; {c['p']}))", "Árboles listados")


def tablas(cfg, resumenes, carpeta):
    encabezado = ["Aristas m", "Lineal (s)", "Binario (s)", "Mejora",
                  "Mem. lineal (KB)", "Mem. binario (KB)", "Grafo (KB)"]
    md = ["# Comparación de branching lineal y binario", "",
          f"Medianas de {cfg['repeticiones']} repeticiones. Mejora = tiempo lineal / tiempo binario. "
          "La memoria es el máximo que pide el algoritmo, sin contar el grafo (que va aparte) "
          "ni la lista de árboles. 1 KB = 1000 bytes.", ""]
    tex = ["% Requiere \\usepackage{booktabs}"]
    for exp, resumen in resumenes.items():
        titulo, eje = descripcion(cfg, exp)
        columnas = [eje, *encabezado]
        filas = [[miles(r["x"]) if exp == "arboles" else str(r["x"]), miles(r["m"]),
                  f"{r['t_lineal']:.3f}", f"{r['t_binario']:.3f}", f"{r['mejora']:.2f}",
                  f"{r['mem_lineal']:.1f}", f"{r['mem_binario']:.1f}", f"{r['grafo_kb']:.1f}"]
                 for r in resumen]
        md += [f"## {titulo}", "", "| " + " | ".join(columnas) + " |",
               "|" + "---:|" * len(columnas), *("| " + " | ".join(f) + " |" for f in filas), ""]
        tex += ["", "\\begin{table}[htbp]", "  \\centering", f"  \\caption{{{titulo}.}}",
                f"  \\label{{tab:{exp}}}", f"  \\begin{{tabular}}{{{'r' * len(columnas)}}}", "    \\toprule",
                "    " + " & ".join(columnas) + " \\\\", "    \\midrule",
                *("    " + " & ".join(c.replace(" ", "\\,") for c in f) + " \\\\" for f in filas),
                "    \\bottomrule", "  \\end{tabular}", "\\end{table}"]
        with open(carpeta / f"resumen_{exp}.csv", "w", newline="", encoding="utf-8") as f:
            escritor = csv.DictWriter(f, resumen[0].keys())
            escritor.writeheader()
            escritor.writerows(resumen)
    (carpeta / "tablas.md").write_text("\n".join(md), encoding="utf-8")
    (carpeta / "tablas.tex").write_text("\n".join(tex) + "\n", encoding="utf-8")


def graficos(cfg, resumenes, carpeta):
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        from matplotlib.ticker import FuncFormatter
    except ImportError:
        print("No está matplotlib: se hicieron las tablas pero no los gráficos.\n"
              "Instálalo con 'pip install matplotlib' y corre de nuevo con --solo-graficos.")
        return
    tinta, tinta2, rejilla = "#191919", "#666666", "#e6e6e6"
    # Color y además marcador y trazo distintos, para que se distingan impresos en gris
    # y cuando las curvas se superponen
    estilo = {"lineal": dict(color="#257de0", marker="o", markersize=8, linestyle="-"),
              "binario": dict(color="#f47230", marker="s", markersize=5.5, linestyle="--")}
    plt.rcParams.update({"font.size": 10, "text.color": tinta, "axes.labelcolor": tinta2,
                         "xtick.color": tinta2, "ytick.color": tinta2, "pdf.fonttype": 42})
    medidas = {"tiempo": ("t", "Tiempo (s)"), "memoria": ("mem", "Memoria máxima del algoritmo (KB)")}
    for exp, resumen in resumenes.items():
        titulo, eje = descripcion(cfg, exp)
        if exp == "densidad":
            eje = "Densidad p"
        xs = [r["x"] for r in resumen]
        for nombre, (campo, ylabel) in medidas.items():
            fig, ax = plt.subplots(figsize=(6.4, 4))
            for v in VERSIONES:
                clave = f"{campo}_{v}"
                ax.fill_between(xs, [r[clave + "_min"] for r in resumen], [r[clave + "_max"] for r in resumen],
                                color=estilo[v]["color"], alpha=0.15, linewidth=0)
                ax.plot(xs, [r[clave] for r in resumen], label=v.capitalize(), linewidth=2,
                        markeredgecolor="white", markeredgewidth=1, **estilo[v])
            ax.set_title(titulo, loc="left", fontsize=11, color=tinta)
            ax.set_xlabel(eje)
            ax.set_ylabel(ylabel)
            ax.set_ylim(0, 1.12 * max(r[f"{campo}_{v}_max"] for r in resumen for v in VERSIONES))
            if exp == "arboles":
                ax.set_xlim(left=0)
                ax.xaxis.set_major_formatter(FuncFormatter(lambda k, _: miles(int(k))))
            ax.grid(axis="y", color=rejilla, linewidth=0.8)
            ax.set_axisbelow(True)
            for lado in ("top", "right", "left"):
                ax.spines[lado].set_visible(False)
            ax.spines["bottom"].set_color("#bbbbbb")
            ax.tick_params(length=0)
            ax.legend(frameon=False, loc="lower right" if nombre == "memoria" else "upper left",
                      handlelength=3)
            fig.tight_layout()
            for ext in ("png", "pdf"):
                fig.savefig(carpeta / f"{exp}_{nombre}.{ext}", dpi=200)
            plt.close(fig)


def entorno(carpeta):
    """Datos de la máquina, para citarlos junto a los resultados."""
    cpu = platform.processor() or platform.machine()
    try:
        for linea in open("/proc/cpuinfo", encoding="utf-8"):
            if linea.startswith("model name"):
                cpu = linea.split(":", 1)[1].strip()
                break
    except OSError:
        pass
    gcc = subprocess.run(["g++", "--version"], capture_output=True, text=True).stdout.splitlines()[0]
    (carpeta / "entorno.txt").write_text(
        f"Última medición: {datetime.now():%Y-%m-%d %H:%M}\nSistema: {platform.platform()}\n"
        f"Procesador: {cpu}\nCompilador: {gcc}\nOpciones: -O3 -std=c++17\n", encoding="utf-8")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--rapido", action="store_true")
    ap.add_argument("--solo", choices=["densidad", "tamano", "arboles"])
    ap.add_argument("--solo-graficos", action="store_true")
    ap.add_argument("--desde-cero", action="store_true")
    a = ap.parse_args()
    cfg = RAPIDA if a.rapido else COMPLETA
    carpeta = RAIZ / "Resultados" / ("comparacion_rapida" if a.rapido else "comparacion")
    ruta = carpeta / "datos.csv"

    if not a.solo_graficos:
        medir(cfg, [a.solo] if a.solo else ["densidad", "tamano", "arboles"], ruta, a.desde_cero)
        entorno(carpeta)
    datos = leer(ruta)
    resumenes = {e: r for e in ("densidad", "tamano", "arboles") if (r := resumir(cfg, e, datos))}
    if not resumenes:
        sys.exit(f"No hay mediciones en {ruta}")
    tablas(cfg, resumenes, carpeta)
    graficos(cfg, resumenes, carpeta)
    print(f"\n{(carpeta / 'tablas.md').read_text(encoding='utf-8')}\nTodo quedó en {carpeta}")


if __name__ == "__main__":
    main()
