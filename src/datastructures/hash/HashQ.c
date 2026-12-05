#include "HashQ.h"

// posicion inicial de la clave
int fn_hashQ(HashQTable hashtable,int key)
{
    return key % hashtable.len;
}

// sondeo cuadratico: index + k*k
int fn_rehashQ(HashQTable hashtable,int index,int k)
{
    return (index+k*k) % hashtable.len;    
}

// insertar en la primera casilla libre o borrada
int fn_insertKey(HashQTable *hashtable,void *data)
{
    int index,n_index,k=0,key;
    key = hashtable->folding(data);
    index = fn_hashQ(*hashtable,key);

    // casilla libre: guardar ahi
    if( hashtable->table[index] == NULL || hashtable->table[index]==hashtable )
    {
        hashtable->table[index] = data;
        hashtable->cant++;
        if(hashtable->verbose)printf("\n K: %d",k);
        return 1;
    }
    else
    {
        // colision i + k^2
        k = 1;
        n_index = fn_rehashQ(*hashtable,index,k);

        while(hashtable->table[n_index] != NULL && hashtable->table[n_index] != hashtable)
        {            
            k += 1;
            n_index = fn_rehashQ(*hashtable,index,k);

        }        
        hashtable->table[n_index] = data;
        hashtable->cant++;
        if(hashtable->verbose)printf("\n K: %d",k);
        return 1;        
    }    
}

// buscar la primera coincidencia
void* fn_searchKey(HashQTable *hashtable,void *data)
{    
    int index,n_index,k=0,key;
    key = hashtable->folding(data);
    index = fn_hashQ(*hashtable,key);

    if(hashtable->table[index]==NULL)
        return NULL;
    void *dataTable = hashtable->table[index];

    // la tabla misma marca una casilla borrada
    if( hashtable!=dataTable && hashtable->comparar(dataTable,data) == 0 )
    {    
        if(hashtable->verbose)printf("\n K: %d",k);
        return dataTable;    
    }

    else
    {
        k = 1;
        n_index = fn_rehashQ(*hashtable,index,k);
        dataTable = hashtable->table[n_index];

        // seguir hasta encontrar una casilla vacia
        while(dataTable != NULL )
        {
            if( hashtable!=dataTable &&  hashtable->comparar(dataTable,data) == 0)
            {
                if(hashtable->verbose)printf("\n K: %d",k);
                return dataTable;    
            }            
            k += 1;
            n_index = fn_rehashQ(*hashtable,index,k);
            dataTable = hashtable->table[n_index];        
        }
        if(hashtable->verbose)printf("\n K: %d",k);
        return NULL;
    }
}

// borrar la primera coincidencia
void* fn_deleteKey(HashQTable *hashtable,void *data)
{    
    int index,n_index,k=0,key;
    key = hashtable->folding(data);
    index = fn_hashQ(*hashtable,key);

    if(hashtable->table[index]==NULL)
        return NULL;
    void *dataTable = hashtable->table[index];

    if( hashtable!=dataTable && hashtable->comparar(dataTable,data) == 0 )
    {    
        if(hashtable->verbose)printf("\n K: %d",k);
        // marcar como borrada
        hashtable->table[index] = hashtable;
        hashtable->cant--;
        return dataTable;
    }

    else
    {
        k = 1;
        n_index = fn_rehashQ(*hashtable,index,k);
        dataTable = hashtable->table[n_index];

        while(dataTable != NULL )
        {            
            if(dataTable != hashtable && hashtable->comparar(dataTable,data) == 0)
            {
                if(hashtable->verbose)printf("\n K: %d",k);
                hashtable->table[n_index] = hashtable;
                hashtable->cant--;
                return dataTable;    
            }            
            k += 1;
            n_index = fn_rehashQ(*hashtable,index,k);
            dataTable = hashtable->table[n_index];        
        }
        return NULL;
    }
}

// si el factor de carga sale del rango, cambiar el tamaño
void remap(HashQTable *hashtable)
{
    if(hashtable->cant == 0)
        return;
    float factor = hashtable->cant *100 / hashtable->len;
    if( factor > hashtable->max || factor < hashtable->min)
    {        
        int inserted = 0;
        void *dataTable;
        void **oldTable = hashtable->table;
        int oldLen = hashtable->len;
        int oldCant = hashtable->cant;
        // nuevo tamaño para quedar en el factor fijo
        hashtable->len = hashtable->cant * 100 / hashtable->fixed;
        hashtable->cant = 0;                
        hashtable->table = calloc( hashtable->len  ,sizeof(void*));
        // volver a insertar todo en la tabla nueva
        for(int i = 0; i < oldLen ; i++)
        {
            dataTable= oldTable[i];
            if( dataTable!=hashtable && dataTable!=NULL)
            {
                fn_insertKey(hashtable,oldTable[i]);
                inserted++;
            }
            if( inserted == oldCant)
                break;            
        }        
        free(oldTable);
    }
}

// guardar en resultados todas las coincidencias
int fn_searchAll(HashQTable *hashtable,void *data,void **resultados)
{
    int n = 0;
    int k = 0;
    int index = fn_hashQ(*hashtable,hashtable->folding(data));
    int n_index = index;
    void *dataTable = hashtable->table[n_index];

    while(dataTable != NULL)
    {
        if(dataTable != hashtable && hashtable->comparar(dataTable,data) == 0)
        {
            resultados[n] = dataTable;
            n++;
        }
        k++;
        n_index = fn_rehashQ(*hashtable,index,k);
        dataTable = hashtable->table[n_index];
    }
    return n;
}

// borrar exactamente ese dato (mismo apuntador)
void* fn_deleteData(HashQTable *hashtable,void *data)
{
    int k = 0;
    int index = fn_hashQ(*hashtable,hashtable->folding(data));
    int n_index = index;
    void *dataTable = hashtable->table[n_index];

    while(dataTable != NULL)
    {
        if(dataTable == data)
        {
            hashtable->table[n_index] = hashtable;
            hashtable->cant--;
            return data;
        }
        k++;
        n_index = fn_rehashQ(*hashtable,index,k);
        dataTable = hashtable->table[n_index];
    }
    return NULL;
}
