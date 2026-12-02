# `get_last_user_input()` no MINIX 3.3.0

**Projeto:** implementação de uma System Call com programa de teste em C.

## 1. Apresentação

Este projeto implementa a função `get_last_user_input()` no MINIX 3.3.0. A chamada consulta o último byte recebido pelo teclado da janela da máquina virtual e permite que um programa em C obtenha esse valor por meio da libc.

O trabalho foi desenvolvido para praticar a arquitetura do MINIX, a comunicação entre processos e serviços do sistema, a integração de uma chamada no Process Manager (PM) e a recompilação do sistema.

## 2. Resumo do funcionamento

O fluxo da consulta é:

1. O usuário digita um caractere na janela da máquina virtual.
2. O driver TTY registra o último byte recebido.
3. O programa de teste chama `get_last_user_input()` pela libc.
4. A libc encaminha a solicitação ao Process Manager.
5. O PM consulta o TTY por IPC e devolve o resultado ao programa.

Nos testes realizados, a implementação identificou `a` como byte `97` e `b` como byte `98`. A opção `--expect 98` também foi validada, com código de saída `0` quando o último byte correspondia a `b`.

## 3. Demonstração do sistema

Assista ao vídeo para acompanhar o funcionamento da System Call `get_last_user_input()`, desde a entrada de caracteres na máquina virtual até a consulta pelo programa de teste em C.

[**▶ Clique aqui para assistir à demonstração da System Call no YouTube.**](https://www.youtube.com/watch?v=sNSzcUo-bss)

## 4. Estrutura do repositório

```text
get_last_user_input/
├── README.md
├── .gitignore
├── LICENSE.MINIX.txt
├── src/
│   └── test_last_input.c
├── patches/
│   ├── 01-tty.patch
│   ├── 02-pm.patch
│   └── 03-libc.patch
└── evidencias/
    ├── 01-compilacao-original-log.png
    ├── 02-compilacao-modificada-log.png
    |── 03-teste-execucao-validado.png
    ├── build-falha.log
    ├── build-modificado.log
    ├── build-original.log
    ├── teste-expect.log
    └── teste-watch.log
```

Os três arquivos em `patches/` reúnem as alterações necessárias à implementação, separadas por camada. O arquivo `src/test_last_input.c` contém o programa de usuário usado para validar a chamada. Os logs e as capturas de tela ficam em `evidencias/`.

## 5. Ambiente e pré-requisitos

- VirtualBox 7.2.8;
- MINIX 3.3.0, arquitetura i386;
- fontes do MINIX 3.3.0 (`minix-src-3.3.0.tar.gz`), extraídas em `/usr/src`;
- pacotes `clang`, `binutils` e, para transferência/acesso remoto, `openssh`;
- PowerShell e cliente OpenSSH no Windows, caso seja utilizado o acesso por SSH.

**Atenção ao espaço em disco:** a máquina virtual utilizada tinha disco de 2 GB, que ficou cheio durante a compilação. Foi necessário limpar o cache de pacotes e remover o arquivo compactado das fontes depois da extração. Reserve espaço adicional para as fontes, ferramentas e arquivos gerados pelo build.

## 6. Preparar o MINIX

Instale o MINIX 3.3.0 na máquina virtual e inicie o sistema pelo disco instalado. Entre como `root` e instale as ferramentas necessárias:

```sh
pkgin update
pkgin install clang
pkgin install binutils
pkgin install openssh
```

Confira se as ferramentas estão disponíveis:

```sh
clang --version
ld --version
df -k
```

### Transferir o pacote de fontes do Windows (opcional)

Para copiar o arquivo `minix-src-3.3.0.tar.gz` do Windows para a VM por SSH, defina uma senha para `root` com `passwd` e habilite o serviço no MINIX (adicione a configuração ao `/etc/rc.conf` apenas uma vez):

```sh
echo 'sshd=YES' >> /etc/rc.conf
sh /usr/pkg/etc/rc.d/sshd start
```

Com a VM desligada, configure o encaminhamento de porta no **PowerShell do Windows**. Troque `MINIX-ULTIMA-ENTRADA` pelo nome da sua VM, se necessário:

```powershell
& 'C:\Program Files\Oracle\VirtualBox\VBoxManage.exe' modifyvm 'MINIX-ULTIMA-ENTRADA' --natpf1 'ssh-entrada,tcp,127.0.0.1,2223,,22'
```

Inicie a VM e, no PowerShell, transfira o arquivo para `/usr/` (ajuste o caminho do arquivo no Windows):

```powershell
scp -P 2223 'C:\Users\USER\Downloads\minix-src-3.3.0.tar.gz' root@127.0.0.1:/usr/
```

Extraia o pacote de fontes em `/usr`, de modo que a árvore fique disponível em `/usr/src`:

```sh
cd /usr
tar -xzf minix-src-3.3.0.tar.gz
ls /usr/src
```

## 7. Compilar o MINIX original

**Esta etapa deve ser realizada antes de aplicar qualquer patch.** Ela valida que o sistema original compila no ambiente preparado.

No terminal do MINIX, execute:

```sh
cd /usr/src
make build > /usr/build-original.log 2>&1
echo $?
tail -n 20 /usr/build-original.log
```

O código de saída esperado é `0`. Confira também se o log apresenta a mensagem `Build finished at:` e se não há erro final de compilação.

### Evidência exigida

A compilação do MINIX original foi realizada na máquina virtual antes da aplicação dos patches. A imagem apresentada na galeria de evidências, ao final deste README, mostra o terminal da VM com o registro do início e da conclusão do build (`Build started at` e `Build finished at`). O arquivo completo `build-original.log` também foi incluído em `evidencias/` para consulta.

**Observação:** a captura de tela foi feita ao consultar o log original preservado após a compilação, e não durante toda a execução do build. Ela documenta o resultado registrado no terminal e no log da VM.

## 8. Aplicar a implementação

Com o acesso SSH configurado na seção anterior, teste a conexão pelo **PowerShell do Windows**:

```powershell
ssh -p 2223 root@127.0.0.1
```

Na primeira conexão, confira a identificação do servidor antes de aceitá-la. Abra o PowerShell na pasta do repositório e transfira os patches e o programa de teste:

```powershell
scp -P 2223 .\patches\01-tty.patch root@127.0.0.1:/home/
scp -P 2223 .\patches\02-pm.patch root@127.0.0.1:/home/
scp -P 2223 .\patches\03-libc.patch root@127.0.0.1:/home/
scp -P 2223 .\src\test_last_input.c root@127.0.0.1:/home/
```

No terminal do MINIX, aplique os patches **na ordem indicada**:

```sh
cd /usr/src
patch -p1 < /home/01-tty.patch
patch -p1 < /home/02-pm.patch
patch -p1 < /home/03-libc.patch
```

Aplique cada patch somente uma vez e sobre a árvore original correspondente ao MINIX 3.3.0. Se o comando indicar rejeições ou arquivos `.rej`, interrompa o procedimento e verifique se as fontes são da versão esperada e se já existem alterações aplicadas.

### O que cada patch modifica

| Arquivo | Responsabilidade |
|---|---|
| `01-tty.patch` | Registra o último byte recebido pelo teclado e permite que o PM consulte esse valor no driver TTY. |
| `02-pm.patch` | Registra a chamada no Process Manager e encaminha a consulta ao TTY por IPC. |
| `03-libc.patch` | Disponibiliza a função `get_last_user_input()` para programas C por meio da libc. |

## 9. Recompilar e executar o programa de teste

Depois de aplicar os patches, no MINIX execute a recompilação:

```sh
cd /usr/src
make MKUPDATE=yes build > /usr/build-last-input.log 2>&1
echo $?
tail -n 20 /usr/build-last-input.log
```

O código de saída esperado é `0`. Em seguida, compile o programa de teste:

```sh
clang -Wall -Wextra /home/test_last_input.c -o /home/test_last_input
```

Reinicie a máquina virtual:

```sh
reboot
```

No menu de inicialização, escolha **`2. Start latest MINIX 3`** para carregar a versão recompilada do sistema.

### Teste interativo

Com o MINIX iniciado, execute o modo de observação:

```sh
/home/test_last_input --watch
```

Durante os 30 segundos de observação, clique na janela da máquina virtual e digite `a` e depois `b`, sem pressionar Enter. O programa deve apresentar valores equivalentes a:

```text
Ultimo byte: 97 (0x61) caractere: 'a'
Ultimo byte: 98 (0x62) caractere: 'b'
```

Para verificar se o último byte armazenado é `b`, digite `b` na janela da VM e execute:

```sh
/home/test_last_input --expect 98
echo $?
```

O resultado esperado é o byte `98` e código de saída `0`. Para fazer uma consulta única, execute:

```sh
/home/test_last_input
```
### Galeria de evidências

As três capturas abaixo utilizam a mesma largura para manter um padrão visual. Clique em qualquer imagem para abri-la em tamanho original.

<p align="center">
  <a href="evidencias/01-compilacao-original-log.png">
    <img src="evidencias/01-compilacao-original-log.png" alt="Terminal da VM com o registro da compilação original do MINIX" width="32%">
  </a>
  <a href="evidencias/02-compilacao-modificada-log.png">
    <img src="evidencias/02-compilacao-modificada-log.png" alt="Registro da compilação do MINIX com a implementação da System Call" width="32%">
  </a>
  <a href="evidencias/03-teste-execucao-validado.png">
    <img src="evidencias/03-teste-execucao-validado.png" alt="Execução do programa de teste da System Call" width="32%">
  </a>
</p>

<p align="center">
  <sub>Compilação do MINIX original • Compilação com os patches • Teste da System Call</sub>
</p>

## 10. Comportamento e limitações

- A função retorna o último byte, entre `0` e `255`, recebido pelo caminho de caracteres normais do teclado da máquina virtual.
- Antes do primeiro caractere recebido após a inicialização do driver, retorna `-1` e define `errno = EAGAIN`.
- A consulta não consome nem apaga o valor registrado. Se não houver nova digitação, o valor permanece.
- A entrada realizada por SSH não atualiza o registro do teclado da janela da VM.
- Enter e Backspace também são caracteres; nos testes, Enter foi observado com valor `13`.
- A implementação não mantém histórico de teclas, não identifica palavras e não realiza decodificação completa de Unicode.
- O modo `--watch` consulta a cada 200 ms e pode não exibir caracteres digitados muito rapidamente.

## 11. Desenvolvedores

Projeto desenvolvido por estudantes do curso de Ciência da Computação da Universidade do Estado do Rio Grande do Norte (UERN).

- **Joelson Dias** — [GitHub](https://github.com/JaelsonDiasJr).
- **Jayanny Santana** — [GitHub](https://github.com/jay-santana).

---

Trabalho acadêmico desenvolvido para estudo da arquitetura do MINIX 3.3.0 e da implementação de chamadas de sistema.
