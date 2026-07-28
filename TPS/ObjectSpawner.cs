using UnityEngine;
using System.Collections;

public class ObjectSpawner : MonoBehaviour
{
    [SerializeField]
    GameObject spawnPrefab;   // 生成するオブジェクト（石・木など）

    [SerializeField]
    float spawnDelay = 2.0f;  // ゲーム開始から生成までの時間（秒）

    // Startはゲーム開始時に1回だけ呼ばれる
    void Start()
    {
        // 指定時間後に生成するコルーチンを開始
        StartCoroutine(SpawnAfterDelay());
    }

    // 指定時間待ってから生成する処理
    IEnumerator SpawnAfterDelay()
    {
        // 指定秒数待つ
        yield return new WaitForSeconds(spawnDelay);

        // このSpawnerオブジェクトの位置に生成
        Instantiate(
            spawnPrefab,
            transform.position,
            transform.rotation
        );
    }
}
