import pandas as pd
import matplotlib.pyplot as plt

def main():
    print("Carregando arquivos CSV...")
    try:
        df_seq = pd.read_csv('benchmark.csv')
        df_par = pd.read_csv('benchmark_parallel.csv')
    except FileNotFoundError as e:
        print(f"Erro: {e}. Certifique-se de que os arquivos estão na mesma pasta.")
        return

    # Limpar possíveis espaços em branco nos nomes das colunas
    df_seq.columns = df_seq.columns.str.strip()
    df_par.columns = df_par.columns.str.strip()

    # Identificar todos os tamanhos de chave presentes nos datasets
    key_sizes = sorted(list(set(df_seq['key_size(bits)'].unique()) | set(df_par['key_size(bits)'].unique())))
    print(f"Tamanhos de chave encontrados: {key_sizes}")

    # Gerar um gráfico para cada tamanho de chave
    for ks in key_sizes:
        print(f"Gerando gráficos para chave de {ks} bits...")
        
        # Filtrar os dados pelo tamanho da chave atual
        df_seq_ks = df_seq[df_seq['key_size(bits)'] == ks]
        df_par_ks = df_par[df_par['key_size(bits)'] == ks]

        # Calcular a média por tamanho de mensagem
        df_seq_mean = df_seq_ks.groupby('message_size(bytes)').mean().reset_index()
        df_par_mean = df_par_ks.groupby('message_size(bytes)').mean().reset_index()

        # Configurar a figura com 2 subgráficos
        fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))

        # --- Gráfico 1: Tempo de Encriptação ---
        ax1.plot(df_seq_mean['message_size(bytes)'], df_seq_mean['encrypt_time(ms)'], 
                 label='Padrão', color='#1f77b4', linewidth=2)
        ax1.plot(df_par_mean['message_size(bytes)'], df_par_mean['encrypt_time(ms)'], 
                 label='Paralelo', color='#ff7f0e', linewidth=2, linestyle='--')
        
        ax1.set_title(f'Tempo de Encriptação (Chave: {ks} bits)', fontsize=14)
        ax1.set_xlabel('Tamanho da Mensagem (bytes)', fontsize=12)
        ax1.set_ylabel('Tempo (ms)', fontsize=12)
        ax1.legend(fontsize=11)
        ax1.grid(True, linestyle=':', alpha=0.7)

        # --- Gráfico 2: Tempo de Decriptação ---
        ax2.plot(df_seq_mean['message_size(bytes)'], df_seq_mean['decrypt_time(ms)'], 
                 label='Padrão', color='#2ca02c', linewidth=2)
        ax2.plot(df_par_mean['message_size(bytes)'], df_par_mean['decrypt_time(ms)'], 
                 label='Paralelo', color='#d62728', linewidth=2, linestyle='--')
        
        ax2.set_title(f'Tempo de Decriptação (Chave: {ks} bits)', fontsize=14)
        ax2.set_xlabel('Tamanho da Mensagem (bytes)', fontsize=12)
        ax2.set_ylabel('Tempo (ms)', fontsize=12)
        ax2.legend(fontsize=11)
        ax2.grid(True, linestyle=':', alpha=0.7)

        # Ajustes finais da imagem
        plt.suptitle(f'Desempenho Comparativo - Tamanho de Chave: {ks} bits', fontsize=16, y=1.05)
        plt.tight_layout()
        
        # Salvar o gráfico dinamicamente com o nome correspondente ao tamanho da chave
        nome_arquivo_saida = f'grafico_desempenho_chave_{ks}_bits.png'
        plt.savefig(nome_arquivo_saida, dpi=300, bbox_inches='tight')
        plt.close() # Fecha a figura atual para liberar memória antes da próxima iteração
        
        print(f"-> Salvo como '{nome_arquivo_saida}'")

if __name__ == "__main__":
    main()