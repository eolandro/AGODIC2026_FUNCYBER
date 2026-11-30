import joblib
import pandas as pd

from automata_main import automata

model = joblib.load('random_forest_model.pkl')

datos = pd.DataFrame([[
    # Valores para las características del modelo
    298.1, #temperatura
    308.6, #temperatura del proceso
    1551, #velocidad de rotación
    42.8, #torque
    0, #desgaste
    0, #type_H
    0, #type_L
    1, #type_M
]], columns= model.feature_names_in_)

resultado = model.predict(datos)[0]
print(f"Resultado del modelo: {resultado}")
if resultado == 0:
    print("sin falla")
else:
    print("con falla")

#integracion del modelo con el automata
evento = str(resultado)
estado = automata.initial_state
print ("Estado inicial del automata: ", estado)

#Buscar el siguiente estado
estado = automata.transitions[estado][evento]
print ("Estado actual: ", estado)

#simulacion de evntos
print("Simulacion de eventos:")
#reinicio del automata
estado = automata.initial_state
#crear la lista de eventos

eventos = [
    "0", #sin falla
    "0", #sin falla
    "1", #con falla
    "I", #reinicio de la maquina
    "D", #detener la maquina
    "R", #INICIAR MANTENIMIENTO

]
for evento in eventos:
    if evento in automata.transitions[estado]:
        nuevo_estado = automata.transitions[estado][evento]
        print(estado, " --(", evento, ")--> ", nuevo_estado)
        estado = nuevo_estado
    else:
        print("evento rechado: ", evento)

print("Estado final del automata: ", estado)
if estado in automata.final_states:
    print(" Proceso completado correctamente ", estado)
else:
    print(" Proceso pendiente por completar ", estado)