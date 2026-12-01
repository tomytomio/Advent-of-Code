#include <stdio.h>
#include <stdlib.h>

struct BT_elt{
	int value;
	int count;
	struct BT_elt *sup;
	struct BT_elt *inf;
};

struct BT_elt *BT_elt_default(int value, int count){
	struct BT_elt* new = malloc(sizeof(struct BT_elt));
	new->value = value;
	new->count = count;
	new->inf = NULL;
	new->sup = NULL;
	return new;
}

int BT_insert_value(struct BT_elt **root, int value){	
	struct BT_elt **temp = root;
	while (*temp != NULL){
		if ((*temp)->value == value){
			break;//exact value temp is not null
		}else if ((*temp)->value < value){
			temp = &((*temp)->sup);
		}else if ((*temp)->value > value){
			temp = &((*temp)->inf);
		}
	}
	if (*temp != NULL){
		(*temp)->count++;
	}else{
		*temp = BT_elt_default(value, 1);
	}
}

void BT_prefix(struct BT_elt *elt){
	if (elt->inf != NULL){
		BT_prefix(elt->inf);
	}
	printf("v:%d|c:%d\n",elt->value, elt->count);
	if (elt->sup != NULL){
		BT_prefix(elt->sup);
	}
}

void BT_postfix(struct BT_elt *elt){
	if (elt->sup != NULL){
		BT_postfix(elt->sup);
	}
	printf("v:%d|c:%d\n",elt->value, elt->count);
	if (elt->inf != NULL){
		BT_postfix(elt->inf);
	}
}

void BT_free(struct BT_elt *elt){
	if (elt->inf != NULL){
		BT_free(elt->inf);
		free(elt->inf);
	}
	if (elt->sup != NULL){
		BT_free(elt->sup);
		free(elt->sup);
	}
}

int BT_insert_count(struct BT_elt **root, int value, int count){	
	struct BT_elt **temp = root;
	while (*temp != NULL){
		if ((*temp)->count <= count){
			temp = &((*temp)->sup);
		}else{
			temp = &((*temp)->inf);
		}
	}
	*temp = BT_elt_default(value, count);
}

void BT_transfer(struct BT_elt *origin, struct BT_elt **target){
	if (origin->inf != NULL){
		BT_transfer(origin->inf, target);
	}
	BT_insert_count(target, origin->value, origin->count);
	if (origin->sup != NULL){
		BT_transfer(origin->sup, target);
	}
}

int main(int argc, char *argv[]){
	if (argc <= 1 ){
		printf("should have more parameter");
		return (0);
	}

	FILE *fptr;
	fptr = fopen(argv[1],"r");
	if (fptr == NULL){
		printf("Failed to open file %s",argv[1]);
		return(0);
	}
	
	struct BT_elt *root = NULL;
	struct BT_elt *res = NULL;
	char ids[5];
	int i = 1;
	int idi;
	for(; fgets(ids, sizeof(ids),fptr); i++){
		idi = atoi(ids);
		printf("%d\n",idi);
		BT_insert_value(&root, idi);
	}

	BT_transfer(root, &res);
	BT_postfix(res);

	BT_free(res);
	free(res);
	BT_free(root);
	free(root);
	return (0);

}
