using UnityEngine;

public class PickupObject : MonoBehaviour
{
    // 上下に動く幅（小さめが見やすい）
    [SerializeField]
    float moveHeight = 0.3f;

    // 動く速さ
    [SerializeField]
    float moveSpeed = 2.0f;

    // 初期位置を保存
    Vector3 startPos;

    void Start()
    {
        // 出現した瞬間の位置を保存
        startPos = transform.position;
    }

    void Update()
    {
        // Sin波でなめらかに上下運動
        float yOffset = Mathf.Sin(Time.time * moveSpeed) * moveHeight;

        transform.position = new Vector3(
            startPos.x,
            startPos.y + yOffset,
            startPos.z
        );
    }

    // プレイヤーと接触したら呼ばれる
    void OnTriggerEnter(Collider other)
    {
        // Playerタグを持っているか確認
        if (other.CompareTag("Player"))
        {
            // プレイヤーの所持スクリプトを取得
            PlayerItem holder = other.GetComponent<PlayerItem>();

            if (holder != null)
            {
                // プレイヤーにアイテムを1つ渡す
                holder.AddItem();

                // 自分自身は消える（拾われた）
                Destroy(gameObject);
            }
        }
    }
}
