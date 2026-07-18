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
    saldo NUMERIC(7 , 2 ),
    CONSTRAINT ck_contas_saldo CHECK (saldo >= 0),
    CONSTRAINT pk_contas PRIMARY KEY (cod_ag , n_conta),
    CONSTRAINT fk_contas_cod_ag FOREIGN KEY (cod_ag)
        REFERENCES agencias (cod_ag),
    CONSTRAINT fk_contas_cod_cli FOREIGN KEY (cod_cli)
        REFERENCES clientes (cod_cli)
);
SELECT 
    *
FROM
    clientes;

insert into clientes values(101,'Oscar A. Melo', 'Rua Doce, 100', 'Quindinlândia');

insert into clientes values(102,'Emma Thomas', 'Rua Rosca, 100', 'Traumalândia');

insert into clientes values(103,'Osmar Ditto', 'Rua Benção, 100', 'Alto Paraíso');

SELECT 
    nome
FROM
    clientes
WHERE
    cidade LIKE '%m%';

SELECT 
    nome
FROM
    clientes
WHERE
    cidade = 'Quindinlândia';

CREATE TABLE emprestimos (
    cod_ag NUMERIC(4) NOT NULL,
    n_empr NUMERIC(7) NOT NULL,
    cod_cli NUMERIC(7) NOT NULL,
    valor FLOAT,
    CONSTRAINT ck_empr_valor CHECK (valor >= 0),
    CONSTRAINT pk_empr PRIMARY KEY (cod_ag , n_empr),
    CONSTRAINT fk_empr_cod_ag FOREIGN KEY (cod_ag)
        REFERENCES agencias (cod_ag),
    CONSTRAINT fk_empr_cod_cli FOREIGN KEY (cod_cli)
        REFERENCES clientes (cod_cli)
);

insert into clientes values (1, 'Jeferson', 'R. 13 de maio, 5', 'Taguatinga');
insert into clientes values (2, 'josé', 'Av. Brasil, 100', 'Samambaia');
insert into clientes values (3, 'Ana', 'R. X, 51', 'Taguatinga');
insert into clientes values (4, 'Rita', 'R. A, 1331', 'Taguatinga');
insert into clientes values (5, 'AAAAAA', 'R. 123', 'Samambaia');
insert into clientes values (6, 'Carlos', 'R. Z, 222', 'Gama');
insert into clientes values (7, 'Celina', 'Av. Brasil, 201', 'Gama');
insert into clientes values (8, 'Oscar A Melo', null, null);

insert into agencias values (10, 'Central', 'Gama');
insert into agencias values (52, 'Barão Geraldo', 'Gama');
insert into agencias values (34, 'Centro', 'Taguatinga');

insert into contas values (10, 12345, 5, 100.00);
insert into contas values (34, 43210, 7, 2000.00);
insert into contas values (52, 56789, 2, 100.00);
insert into contas values (52, 91011, 6, 500.00);
insert into contas values (10, 12131, 1, 3000.00);

insert into emprestimos values (10, 25, 1, 2000.00);
insert into emprestimos values (52, 315, 2, 20000.00);
insert into emprestimos values (34, 1021, 3, 10000.00);
insert into emprestimos values (52, 421, 4, 50000.00);
insert into emprestimos values (10, 26, 5, 30000.00);
insert into emprestimos values (52, 541, 1, 1000.00);



# mostre o nome dos clientes cuja cidade é Taguatinga

select nome 
from clientes
where cidade = 'Taguatinga';

# mostre as agências com saldo de contas acima de 2999.99

select A.cod_ag, nome
from agencias A inner join contas C
on A.cod_ag = C.cod_ag
where saldo >= 3000;

# mostre as agências com valor de empréstimos acima de 5000

select A.cod_ag, nome
from agencias A inner join emprestimos E
on A.cod_ag = E.cod_ag
where valor > 5000;

# mostre os clientes que tenham contas ou empréstimos na agência de código 10

select nome
from clientes CL inner join contas CO
on CL.cod_cli = CO.cod_cli
where cod_ag = 10
union 
select nome
from clientes CL inner join emprestimos EM
on CL.cod_cli = EM.cod_cli
where cod_ag = 10;

# mostre os clientes que tenham contas e empréstimos na agência de código 10
# mostre o nome do cliente com maior saldo de contas
# mostre o nome do cliente com maior valor de empréstimos
# mostre o total de saldos por agência
# mostre o total de empréstimos por agência
# mostre os clientes que tenham a letra A no nome
# mostre as agências da cidade do Gama