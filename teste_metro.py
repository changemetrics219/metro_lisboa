import requests
import json
from datetime import datetime
import time

nomes_linhas = { #Recomendado pela DOc da API 
    "amarela": "Amarela",
    "azul": "Azul",
    "verde": "Verde",
    "vermelha": "Vermelha"
}

while True:
    try:
        request = requests.get('https://app.metrolisboa.pt/status/getLinhas.php')
        if request.status_code == 200:
            print("Pedido bem sucedido\n")
            data = request.json()
            linhas = data.get('resposta', {})  
            
           
            problemas = [] # Lista para guardar problemas
            for nome, estado in linhas.items():
                if nome.startswith("tipo_msg"):
                    continue
                estado_limpo = estado.strip().lower()
                nome_cap = nomes_linhas.get(nome, nome.capitalize())  # Usa mapeamento se existir
                print(f"Linha: {nome_cap} | Estado: {estado_limpo}")
                
                if estado_limpo != "ok":
                    problemas.append((nome_cap, estado.strip(), datetime.now().strftime('%Y-%m-%d %H:%M:%S')))
            
            if problemas: # caso existam problemas serão gravados no ficheiro
                with open("metro_lisboa.csv", "a") as file:
                    for linha, estado, timestamp in problemas:
                        file.write(f"{linha},{estado},{timestamp}\n")
                print("Problemas registados no ficheiro.")
            
            print(f"\nAtualizado em: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        else:
            print(f"Falha na conexão: {request.status_code}")
    
    except Exception as e:
        print(f"Erro: {e}")
    
    time.sleep(10)  