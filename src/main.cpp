#include <open62541/client.h>
#include <open62541/client_highlevel.h>
#include <cstdio>
#include <ctime>
#include <string>

int main() {

    srand((unsigned)time(NULL));   // <-- Inicializa aqui!

    /* Cria cliente */
    UA_Client *client = UA_Client_new();
    UA_ClientConfig *config = UA_Client_getConfig(client);
    config->securityMode = UA_MESSAGESECURITYMODE_NONE;
    config->securityPolicyUri = UA_STRING_ALLOC("http://opcfoundation.org/UA/SecurityPolicy#None");

    config->clientDescription.applicationUri =
        UA_STRING_ALLOC("urn:my-opcua-client");
    config->clientDescription.productUri =
        UA_STRING_ALLOC("urn:my-opcua-client:product");
    config->clientDescription.applicationName =
        UA_LOCALIZEDTEXT_ALLOC("en-US", "My OPC UA Client");
    config->timeout = 5000;

    /* Conecta */
    UA_StatusCode status =
        UA_Client_connect(client, "opc.tcp://DESKTOP-39ETONK:4840");

    if(status != UA_STATUSCODE_GOOD) {
        printf("Erro ao conectar: 0x%08X\n", status);
        UA_Client_delete(client);
        return status;
    }

    /* Lê tempo do servidor */
    UA_NodeId nodeId =
        UA_NODEID_NUMERIC(0, UA_NS0ID_SERVER_SERVERSTATUS_CURRENTTIME);

    UA_Variant value;
    UA_Variant_init(&value);

    status = UA_Client_readValueAttribute(client, nodeId, &value);

    if(status == UA_STATUSCODE_GOOD) {

        /* Escolhe um node aleatório */
        int quantidade_no = 5;
        int randomNode = rand() % quantidade_no;

        std::string nodeName = "NODE." + std::to_string(randomNode);
        printf("Node escolhido: %s\n", nodeName.c_str());

        /* NodeId correto */
        UA_NodeId targetNode = UA_NODEID_STRING_ALLOC(1, nodeName.c_str());

        /* Double aleatório */
        double randomValue = ((double)rand() / RAND_MAX) * 100.0;
        printf("Escrevendo valor aleatorio: %f\n", randomValue);

        UA_Variant valueToWrite;
        UA_Variant_setScalar(&valueToWrite, &randomValue,
                             &UA_TYPES[UA_TYPES_DOUBLE]);

        /* Envia para o servidor */
        status = UA_Client_writeValueAttribute(client, targetNode, &valueToWrite);

        if(status == UA_STATUSCODE_GOOD)
            printf("Valor escrito com sucesso!\n");
        else
            printf("Falha ao escrever: 0x%08X\n", status);

        UA_NodeId_clear(&targetNode);
    }

    UA_Variant_clear(&value);

    UA_Client_delete(client);
    return 0;
}
