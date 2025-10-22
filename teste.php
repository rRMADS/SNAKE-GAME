<?php

//* DATA: 21/08/2025
//* AUTOR: RYAN MATHEUS
//* LISTA DE EXERCICIOS: EXERCICIO 07

echo "DIGITE O NOME DE USUARIO: \n";
$nome_usuario = fgets(STDIN);
$nome_usuario = trim($nome_usuario);
echo "DIGITE A SENHA: \n";
$senha = fgets(STDIN);
$senha = trim($senha);

$nome_usuario = strtoupper($nome_usuario); 
$senha = strtoupper($senha);


if ($nome_usuario == "RYAN MATHEUS" && $senha == "10032005"){
    echo "ACESSO LIBERADO\n";
}else{
    echo "ACESSO NEGADO";
    exit;
}

const saldo_disponivel = 3000;

echo "=====================================\n";
echo "SEJA BEM VINDO AO BANCO REYNOLDS\n";
echo "=====================================\n";
echo "O QUE DESEJA REALIZAR HOJE?\n";
echo "SEU SALDO É DE: " . saldo_disponivel . "\n";
echo "\n";
echo "(1) SAQUE \n";
echo "(2) CONSULTAR SALDO \n";
$opção = fgets(STDIN);
$opção = trim($opção);

$opção = strtoupper($opção);
switch ($opção){
    case "1":
    echo "DIGITE O VALOR DO SAQUE QUE DESEJA EFETUAR\n";
    $saque = fgets(STDIN);
    $saque = trim($saque);
        if ($saque <= 3000){
            echo "SAQUE LIBERADO\n";
            echo "(3) PARA CONFIRMAR O SAQUE?\n";
            echo "(4) PARA CANCELAR O SAQUE?\n";
            $opção = fgets(STDIN);
            $opção = trim($opção);
                switch ($opção){
                case "3";
                    echo "SAQUE REALIZADO COM SUCESSO, O SALDO ATUALIZADO DA CONTA É DE " . saldo_disponivel-$saque . "\n";;
                    echo "TENHA UM OTIMO DIA!!";
                    break;
                    
                case "4";
                    echo "OPERAÇÃO CANCELADA";
                    exit;
                }
        }else 
        echo "SALDO INDISPONIVEL";
        exit;
        
                  
    case "2";
    echo "SEU SALDO ATUAL É DE " . saldo_disponivel;
}


?>