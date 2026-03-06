import requests
import json
from datetime import datetime
import time

while True:
    request = requests.get('https://app.metrolisboa.pt/status/getLinhas.php')
    if request.status_code == 200:
        print("Pedido bem sucedido\n")
        data = request.json() 
        linhas = data['resposta']
        while True:
            for nome, estado in linhas.items():
                if nome.startswith("tipo_msg"):
                    continue
                estado_limpo = estado.strip().lower()
                nome_cap = nome.capitalize()
                print(f"Linha: {nome_cap} | Estado: {estado_limpo}")
                if estado != "ok":
                    with open("metro_lisboa.csv", "a") as file:
                        file.write(f"Linha: {nome.capitalize()}\n")
                        file.write(f"Estado: {estado}\n\n")
                        file.write(f"Timestamp: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")    
                else: 
                    continue
            print(datetime.now().strftime('%Y-%m-%d %H:%M:%S')) 
            time.sleep(10)
    else:
        print("Falha na conexão")
        