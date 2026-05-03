% Facts
parent(john, mary).
parent(john, sam).
parent(mary, alice).
parent(sam, tom).

male(john).
male(sam).
male(tom).

female(mary).
female(alice).

% Rules
father(X, Y) :- parent(X, Y), male(X).
mother(X, Y) :- parent(X, Y), female(X).

grandparent(X, Y) :- parent(X, Z), parent(Z, Y).

sibling(X, Y) :- parent(Z, X), parent(Z, Y), X \= Y.