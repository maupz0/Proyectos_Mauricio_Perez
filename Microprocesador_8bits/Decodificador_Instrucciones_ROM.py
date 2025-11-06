instrucciones = [
    "ADD K ACC 0",
    "BZ 0 0 0", #salta 2
    "ADD K ACC 10",
    "ADD K ACC 3", #acc 3
    "SAVE R ACC 1", #acc 3  r[1] = 3 'b00000011
    "ADD K ACC 5", #acc 8
    "SUB R ACC 1", #acc 5 - 00000101
    "AND K ACC 4", #and 00000100 con 00000101 - queda 00000100 = acc 4
    "OR K ACC 5", #or 00000101 con 00000100 - queda 00000101 = acc 5
    "XOR K ACC 5", #xor 00000111 con 00000101 - queda 00000010 = acc 2
    "SAVE R ACC 2", #acc 2  r[2] = 2 'b00000010
    "NOT R ACC 2", #acc 'b00000010 not - 'b11111101 en hexa FD
    "MOV K ACC 10", #acc 10 'b1010
    "MOV R ACC 1", #acc 3
    "JMP K 0 0", #loop de nuevo a 0
]

operacion = [instruccion.split()[0] for instruccion in instrucciones]
formato = [instruccion.split()[1] for instruccion in instrucciones]
num_text1 = [instruccion.split()[2] for instruccion in instrucciones]
num_text2 = [instruccion.split()[3] for instruccion in instrucciones]

numeros = [format(int(x), '08b') if x.isdigit() else '00000000' for x in num_text2]

def casos(operacion, formato):
    valor = {
        "ADD, K": "00000",
        "ADD, R": "10000",
        "SUB, K": "00001",
        "SUB, R": "10001",
        "AND, K": "00010",
        "AND, R": "10010",
        "OR, K":  "00011",
        "OR, R":  "10011",
        "NOT, R": "10100",
        "XOR, K": "00101",
        "XOR, R": "10101",
        "MOV, K": "00110",
        "MOV, R": "10110",
        "SAVE, R": "10111",
        "JMP, K": "01000",
        ("BZ", None): "01001",
        ("BC", None): "01010",
        }

    if operacion in ["BZ", "BC"]:
        clave = (operacion, None)
    else:
        clave = f"{operacion}, {formato}"

    return valor.get(clave, "ERROR")

f_opcodes = [casos(op, fmt) for op, fmt in zip(operacion, formato)]

instrucciones_bin = [fcod + num for fcod, num in zip(f_opcodes, numeros)]

for final in instrucciones_bin:
    print(final)