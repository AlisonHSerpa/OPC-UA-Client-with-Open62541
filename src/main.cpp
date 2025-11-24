#include <open62541/client.h>
#include <open62541/client_highlevel.h>
#include <cstdio>

int main() {

    /* Cria um novo cliente OPC UA */
    UA_Client *client = UA_Client_new();
    UA_ClientConfig *config = UA_Client_getConfig(client);
    config->securityMode = UA_MESSAGESECURITYMODE_NONE;
    config->securityPolicyUri = UA_STRING_ALLOC("http://opcfoundation.org/UA/SecurityPolicy#None");

    /* --------------------------------------------------------------------- *
     * CONFIGURAÇÃO DA DESCRIÇÃO DO CLIENTE
     *
     * Isso é obrigatório: servidores OPC UA rejeitam sessões sem campos
     * básicos preenchidos, como ApplicationURI e ApplicationName.
     * --------------------------------------------------------------------- */

    config->clientDescription.applicationUri =
        UA_STRING_ALLOC("urn:my-opcua-client");

    config->clientDescription.productUri =
        UA_STRING_ALLOC("urn:my-opcua-client:product");

    config->clientDescription.applicationName =
        UA_LOCALIZEDTEXT_ALLOC("en-US", "My OPC UA Client");

    /* --------------------------------------------------------------------- *
     * TIMEOUT OPCIONAL
     *
     * Aumenta o tempo de espera para conexões e respostas do servidor.
     * 5000 ms = 5 segundos.
     * --------------------------------------------------------------------- */
    config->timeout = 5000;

    /* --------------------------------------------------------------------- *
     * CONECTA AO SERVIDOR OPC UA
     *
     * Aqui o cliente abre um SecureChannel e cria/ativa a sessão.
     * Se falhar, encerramos o cliente.
     * --------------------------------------------------------------------- */
    UA_StatusCode status =
        UA_Client_connect(client, "opc.tcp://DESKTOP-39ETONK:4840");

    if(status != UA_STATUSCODE_GOOD) {
        printf("Erro ao conectar: 0x%08X\n", status);
        UA_Client_delete(client);
        return status;
    }

    /* --------------------------------------------------------------------- *
     * LEITURA DE UM NÓ PADRÃO DO SERVIDOR
     *
     * NodeId usado:
     *   Server_ServerStatus_CurrentTime
     *   (Namespace 0, Identificador 2258)
     *
     * Esse NodeId SEMPRE existe em qualquer servidor OPC UA.
     * --------------------------------------------------------------------- */

    UA_NodeId nodeId =
        UA_NODEID_NUMERIC(0, UA_NS0ID_SERVER_SERVERSTATUS_CURRENTTIME);

    UA_Variant value;
    UA_Variant_init(&value);

    /* Faz a leitura do atributo Value */
    status = UA_Client_readValueAttribute(client, nodeId, &value);

    if(status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_DATETIME])) {

        /* Converte o DateTime interno para struct legível */
        UA_DateTime dt = *(UA_DateTime*)value.data;
        UA_DateTimeStruct t = UA_DateTime_toStruct(dt);

        printf("Server time = %02d:%02d:%02d\n",
               t.hour, t.min, t.sec);

    } else {
        printf("Falha ao ler o valor: 0x%08X\n", status);
    }

    /* Libera memória utilizada pela variant */
    UA_Variant_clear(&value);

    /* --------------------------------------------------------------------- *
     * DESCONEXÃO E LIMPEZA
     *
     * UA_Client_delete() automaticamente:
     *  - Fecha a sessão
     *  - Fecha o SecureChannel
     *  - Libera recursos
     * --------------------------------------------------------------------- */
    UA_Client_delete(client);

    return 0;
}

