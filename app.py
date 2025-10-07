from flask import Flask, render_template, request
import subprocess

app = Flask(__name__)

@app.route("/", methods=["GET", "POST"])
def index():
    lexico = ""
    sintactico = ""
    semantico = ""
    validaciones = ""
    code_input = ""

    if request.method == "POST":
        code_input = request.form["code"]
        try:
            process = subprocess.Popen(
                ["./uniremin"],
                stdin=subprocess.PIPE,
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                text=True
            )
            out, err = process.communicate(code_input)
            output = out if out else err

            # Dividir por secciones
            parts_lex = output.split("=== SINTACTICO ===")
            parts_sint = parts_lex[1].split("=== SEMANTICO ===") if len(parts_lex) > 1 else ["", ""]
            parts_sem = parts_sint[1].split("=== VALIDACIONES ===") if len(parts_sint) > 1 else ["", ""]

            lexico = parts_lex[0].replace("=== LEXICO ===", "").strip()
            sintactico = parts_sint[0].strip() if len(parts_sint) > 0 else ""
            semantico = parts_sem[0].strip() if len(parts_sem) > 0 else ""
            validaciones = parts_sem[1].strip() if len(parts_sem) > 1 else ""

        except Exception as e:
            validaciones = f"Error ejecutando el analizador: {e}"

    return render_template(
        "index.html",
        lexico=lexico,
        sintactico=sintactico,
        semantico=semantico,
        validaciones=validaciones,
        code_input=code_input
    )

if __name__ == "__main__":
    app.run(debug=True)


