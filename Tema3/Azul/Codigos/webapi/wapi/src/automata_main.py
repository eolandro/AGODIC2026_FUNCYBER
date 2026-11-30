from automata.fa.dfa import DFA

automata = DFA(
    states={
        'Normal', #Maquina en funcionamiento normal
        'Alerta', #Se detecto una posible falla
        'Detenido', #Maquina fuera de servicio
        'Mantenimiento', #Maquina en proceso de revision
    },
    #Definicion de los estados iniciales y finales
    #0 = Randmon forest no detecta falla
    #1 = Random forest detecta falla
    #D = Detener maquina
    #R = Revisar maquina
    #I = Reiniciar maquina

    input_symbols={'0', '1', 'D', 'R', 'I'},

    transitions={
        'Normal': {
            '0': 'Normal', #No detecta falla RF
            '1': 'Alerta', #Detecta falla RF
        },
        'Alerta': {
            '0': 'Normal',
            '1': 'Alerta',
            'D': 'Detenido', #Detecta falla RF
        },
        'Detenido': {
            'R': 'Mantenimiento', #PERMITE INICIAR REVISION DE MAQUINA
        },
        'Mantenimiento': {
            'I': 'Normal' #REINICIA MAQUINA DESPUES DE REVISION
        }
    },

    initial_state='Normal',
    final_states={'Normal'},  # <-- Aquí faltaba la coma
    allow_partial=True #Secuencias no permitidas seran rechazadas

)
