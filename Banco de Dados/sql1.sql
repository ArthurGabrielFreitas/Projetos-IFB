create database bancario_IFB;

use bancario_IFB;

CREATE TABLE agencias (
    cod_ag NUMERIC(4) NOT NULL PRIMARY KEY,
    nome VARCHAR(50) NOT NULL UNIQUE,
    cidade VARCHAR(50)
);

CREATE TABLE clientes (
    cod_cli NUMERIC(7) NOT NULL PRIMARY KEY,
    nome VARCHAR(50) NOT NULL,
    endereco VARCHAR(100),
    cidade VARCHAR(50)
);

CREATE TABLE contas (
    cod_ag NUMERIC(4) NOT NULL,
    n_conta NUMERIC(7) NOT NULL,
    cod_cli NUMERIC(7) NOT NULL,
    saldo NUMERIC(5 , 2 ),
    CONSTRAINT ck_contas_saldo CHECK (saldo >= 0),
    CONSTRAINT pk_contas PRIMARY KEY (cod_ag , n_conta),
    CONSTRAINT fk_contas_cod_ag FOREIGN KEY (cod_ag)
        REFERENCES agencias (cod_ag),
    CONSTRAINT fk_contas_cod_cli FOREIGN KEY (cod_cli)
        REFERENCES clientes (cod_cli)
);
SELECT *
FROM	clientes;

insert into clientes values(101,'Oscar A. Melo', 'Rua Doce, 100', 'Quindinlândia');

insert into clientes values(102,'Emma Thomas', 'Rua Rosca, 100', 'Traumalândia');

insert into clientes values(103,'Osmar Ditto', 'Rua Benção, 100', 'Alto Paraíso');

SELECT nome
FROM clientes
WHERE cidade LIKE '%m%';

select nome
from clientes
where cidade = 'Quindinlândia';