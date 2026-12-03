from flask import Flask, request, render_template_string, session, redirect, url_for
import sqlite3
import bcrypt
import pyotp
from pathlib import Path

app = Flask(__name__)
app.secret_key = 'super_secreta' # Necesario para guardar datos de sesión entre las dos etapas
DB_PATH = Path('basededatos.sqlite') # Asegúrate de que este nombre coincida con tu base de datos

# --- INTERFACES HTML ---
HTML_LOGIN = """
<!DOCTYPE html>
<html>
<body style="font-family: Arial; text-align: center; margin-top: 50px;">
    <h2>Etapa 1: Iniciar Sesión</h2>
    {% if error %}<p style="color: red;">{{ error }}</p>{% endif %}
    <form method="POST">
        <input type="text" name="no_empleado" placeholder="Número de Empleado" required><br><br>
        <input type="password" name="password" placeholder="Contraseña" required><br><br>
        <button type="submit">Siguiente</button>
    </form>
</body>
</html>
"""

HTML_TOTP = """
<!DOCTYPE html>
<html>
<body style="font-family: Arial; text-align: center; margin-top: 50px;">
    <h2>Etapa 2: Autenticación Multifactor</h2>
    <p>Ingresa el código de tu aplicación autenticadora</p>
    {% if error %}<p style="color: red;">{{ error }}</p>{% endif %}
    <form method="POST">
        <input type="text" name="codigo_totp" placeholder="Código de 6 dígitos" required><br><br>
        <button type="submit">Autenticar</button>
    </form>
</body>
</html>
"""

HTML_EXITO = """
<!DOCTYPE html>
<html>
<body style="font-family: Arial; text-align: center; margin-top: 50px; background-color: #e6ffe6;">
    <h1 style="color: green;">¡Bienvenido {{ nombre }}, autenticación correcta!</h1>
    <a href="/">Volver al inicio</a>
</body>
</html>
"""

# --- RUTAS DE LA APLICACIÓN ---

@app.route('/', methods=['GET', 'POST'])
def login():
    if request.method == 'POST':
        no_empleado = request.form['no_empleado']
        password = request.form['password']

        con = sqlite3.connect(str(DB_PATH.resolve()))
        cur = con.cursor()
        
        # Mitigación de SQL Injection usando parámetros preparados (?)
        cur.execute("SELECT * FROM usuarios WHERE numempleado = ?", [no_empleado])
        row = cur.fetchone()
        con.close()

        if row:
            db_hash = row[3] # Columna HASH
            # Validación de la contraseña con bcrypt (uso de Salt)
            if bcrypt.checkpw(password.encode('utf-8'), db_hash.encode('utf-8')):
                # Guardamos datos temporalmente en la sesión para la etapa 2
                session['nombre'] = row[2]
                session['semilla'] = row[4]
                return redirect(url_for('totp'))
            
        return render_template_string(HTML_LOGIN, error="Usuario o contraseña incorrectos")

    session.clear() # Limpiar sesiones previas al entrar
    return render_template_string(HTML_LOGIN)

@app.route('/totp', methods=['GET', 'POST'])
def totp():
    if 'semilla' not in session:
        return redirect(url_for('login'))

    if request.method == 'POST':
        codigo_ingresado = request.form['codigo_totp']
        semilla_usuario = session['semilla']
        nombre_usuario = session['nombre']

        # Validación del código TOTP
        totp = pyotp.TOTP(semilla_usuario)
        if totp.verify(codigo_ingresado):
            session.clear() # Por seguridad, limpiamos la sesión al terminar
            return render_template_string(HTML_EXITO, nombre=nombre_usuario)
        else:
            return render_template_string(HTML_TOTP, error="Código incorrecto o expirado")

    return render_template_string(HTML_TOTP)

if __name__ == "__main__":
    app.run(debug=True, port=5000)