
<h1 align="center">Como criar um projeto Open62541</h1>
<p align="center">baixar, instalar e preparar o CLion</p>


## 1. **Instalando o Open62541 no Windows**

Primeiro, instale a biblioteca usando o **vcpkg**:

```bash
vcpkg install open62541:x64-windows
```

Ou, se quiser a versão *amalgamation* (um único header incluível):

```bash
vcpkg install open62541[amalgamation]:x64-windows
```

> 💡 Observação:
> O triplet `x64-windows` usa o compilador **MSVC**, não MinGW.

---

## 2. **Estrutura básica do projeto**

Crie um diretório com a seguinte estrutura:

```
/PROJETO
    src/
        main.cpp
    CMakeLists.txt
```

---

## 3. **Criando o CMakeLists.txt**

Aqui está um `CMakeLists.txt` simples e correto para usar o open62541 instalado pelo vcpkg:

```cmake
cmake_minimum_required(VERSION 3.16)
project(<INSIRA O NOME DO EXE DO PROJETO> CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Encontra a biblioteca instalada via vcpkg
find_package(open62541 CONFIG REQUIRED)

# 2. Cria o executável principal
add_executable(<INSIRA O NOME DO EXE DO PROJETO> src/main.cpp)

# 3. Vincula o open62541 ao executável
target_link_libraries(<INSIRA O NOME DO EXE DO PROJETO> PRIVATE open62541::open62541)
```

---

## 4. **Compilando o projeto pelo terminal**

Dentro do diretório do seu projeto, execute:

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

Isso gera o executável final já linkado com o Open62541.

Agora basta editar o arquivo:

```
src/main.cpp
```

e escrever seu código OPC UA.

---

# 5. **Configurando o CLion para usar o Open62541**

Se você instalou o open62541 via vcpkg usando o triplet padrão `x64-windows`, ele foi compilado com **MSVC** — portanto, você deve usar o Visual Studio toolchain no CLion.

### ✔️ Passo 1 — Instalar Visual Studio (com "Desktop development with C++")

### ✔️ Passo 2 — Configurar Toolchain no CLion

1. Abra o CLion
2. Vá em **Settings → Build, Execution, Deployment → Toolchains**
3. Clique no botão **"+"**
4. Escolha **Visual Studio**
5. O CLion detectará automaticamente MSVC, CMake e Ninja
6. Clique **Apply**

---

### ✔️ Passo 3 — Criar perfis de CMake

Vá em:

**Settings → Build, Execution, Deployment → CMake**

Crie dois perfis:

### 🔹 **Debug**

```
Profile: Debug
Toolchain: Visual Studio
Generator: Ninja
```

### 🔹 **Release**

```
Profile: Release
Toolchain: Visual Studio
Generator: Ninja
```

Clique **Apply**.

---

### ✔️ Passo 4 — Reiniciar o CLion

Feche e abra o CLion para garantir que todas as configurações foram recarregadas.

---

# 🎉 Pronto!

Agora seu ambiente está configurado corretamente, para mais informações, acesse a [documentação ofinal oficial](https://open62541.org/doc/master/building.html#building).

* Open62541 instalado com vcpkg
* Projeto moderninho com CMake
* CLion configurado com MSVC
* Build funcionando com Ninja


